import numpy as np
import tensorflow as tf
from tensorflow.keras import layers, models, datasets
import pickle
from matplotlib import pyplot as plt
import time
import math
from tensorflow.keras.utils import plot_model

def plot_history(history: dict) -> None:
	# Summarize history for accuracy.
	#plt.grid()
	plt.gca().yaxis.grid(True)
	plt.plot(history['accuracy'])
	plt.plot(history['val_accuracy'])
	plt.title('Model accuracy')
	plt.ylabel('Accuracy')
	plt.xlabel('Epoch')
	plt.xticks(range(0, 10, 1))
	plt.legend(['Train', 'Validation'], loc='center right')
	plt.savefig('history_accuracy.png')
	# Summarize history for loss.
	plt.cla()
	#plt.grid()
	plt.gca().yaxis.grid(True)
	plt.plot(history['loss'])
	plt.plot(history['val_loss'])
	plt.title('Model loss')
	plt.ylabel('Loss')
	plt.xlabel('Epoch')
	plt.xticks(range(0, 10, 1))
	plt.legend(['Train', 'Validation'], loc='center right')
	plt.savefig('history_loss.png')
# ==============================================================================
# 1. Model Definition (Adjusted for HLS Compatibility)
# ==============================================================================
def create_model():
    model = models.Sequential([
        # Separable Conv: combines Depthwise + Pointwise in one layer
        layers.SeparableConv2D(filters=4,           # Final output channels
                               kernel_size=7,       # Like depthwise 7x7
                               padding='same',      # Keep output shape 28x28
                               activation='relu',
                               input_shape=(28, 28, 1)),

        layers.MaxPooling2D(pool_size=2),  # 28x28 → 14x14
        layers.Flatten(),                  # 14x14x4 = 784
        layers.Dense(10, activation='softmax')
    ])
    model.compile(optimizer='adam',
                  loss='sparse_categorical_crossentropy',
                  metrics=['accuracy'])
    return model


# ==============================================================================
# 2. Weight Export (HLS-Compatible Format)
# ==============================================================================


import numpy as np

def save_weights(model):
    # Get relevant layers
    sep_layer = model.layers[0]       # SeparableConv2D
    dense_layer = model.layers[3]     # Flatten is layer 2, Dense is layer 3

    # ---- Extract weights ----
    # SeparableConv2D weights: [depthwise_kernel, pointwise_kernel, biases]
    dw_weights = sep_layer.get_weights()[0].squeeze()       # (7, 7)
    pw_weights = sep_layer.get_weights()[1].reshape(-1)  # (4,)
    conv_biases = sep_layer.get_weights()[2]                # (4,)

    dense_weights = dense_layer.get_weights()[0].T          # (10, 784)
    dense_bias = dense_layer.get_weights()[1]               # (10,)

    # ---- Generate conv_weights.h ----
    with open("conv_weights.h", "w") as f:
        f.write("#ifndef CONV_WEIGHTS_H\n#define CONV_WEIGHTS_H\n")
        f.write('#include "cnn.hh"\n\n')

        # Depthwise weights (7x7)
        f.write("const data_t conv_depthwise_weights[7][7] = {\n")
        for row in dw_weights:
            f.write("    {%s},\n" % ", ".join(f"data_t(%0.8f)" % w for w in row))
        f.write("};\n\n")

        # Pointwise weights (4)
        f.write("const data_t conv_pointwise_weights[4] = {\n    ")
        f.write(", ".join(f"data_t({w:.8f})" for w in pw_weights))
        f.write("\n};\n\n")

        # Biases
        f.write("const data_t conv_biases[4] = {\n    ")
        f.write(", ".join(f"data_t({b:.8f})" for b in conv_biases))
        f.write("\n};\n#endif\n")

    # ---- Generate dense_weights.h ----
    with open("dense_weights.h", "w") as f:
        f.write("#ifndef DENSE_WEIGHTS_H\n#define DENSE_WEIGHTS_H\n")
        f.write('#include "cnn.hh"\n\n')

        # Dense weights (10x784)
        f.write("const data_t dense_weights[10][784] = {\n")
        for n in range(10):
            f.write("    {%s},\n" % ", ".join(f"data_t({w:.8f})" % w for w in dense_weights[n]))
        f.write("};\n\n")

        # Dense bias (10)
        f.write("const data_t dense_bias[10] = {\n    ")
        f.write(", ".join(f"data_t({b:.8f})" for b in dense_bias))
        f.write("\n};\n#endif\n")


# ==============================================================================
# 3. Training & Export (Same as Before)
# ==============================================================================


def main() -> None:
    (train_images, train_labels), (test_images, test_labels) = datasets.mnist.load_data()
    train_images = train_images.reshape((60000, 28, 28, 1)).astype('float32') / 255
    test_images = test_images.reshape((10000, 28, 28, 1)).astype('float32') / 255

    model = create_model()
    history = model.fit(train_images, train_labels, epochs=10, batch_size=8, validation_split=0.2, shuffle=True,
                        verbose=1)
    #model.fit(train_images, train_labels, epochs=6, batch_size=64)
    model.save("model.h5")
    # Save training history.
    with open('train_history_dict', 'wb') as f:
        pickle.dump(history.history, f)

        print('model saved as \'model.h5\'')
    save_weights(model)
    print(model.summary())

    # Evaluate model.
    _, acc = model.evaluate(test_images, test_labels, verbose=1)
    print('Accuracy: %.3f' % (acc * 100.0))

    # Computation time of a prediction.
    time_ms_sum = 0
    num_predictions = int(test_images.shape[0] / 100)
    for i in range(num_predictions):
        print('Making some prediction to measure time taken...'
              + str(i + 1) + '/' + str(num_predictions), end='\r')
        start = time.time()
        model.predict(test_images[i].reshape(1, 28, 28, 1), verbose=0)
        end = time.time()
        time_ms_sum += (end - start) * 1000
    time_ms = time_ms_sum / num_predictions

    print('Mean time taken for a prediction: ' + str(round(time_ms, 4)) + ' ms')

    # Plot model in model.png.
    plot_model(model, 'model.png', show_layer_activations=True,
               show_shapes=True, show_dtype=True, rankdir='TB', dpi=100)

    # Save model summary and accuracy in model.txt.
    with open('model.txt', 'w') as f:
        model.summary(print_fn=lambda x: f.write(x + '\n'))
        # print('\nAccuracy on test set: %.3f' % (acc * 100.0), file=f)
        print('\nMean time taken for a prediction: ' + str(round(time_ms, 4))
              + ' ms', file=f)

    # Load training history and plot.
    history = pickle.load(open('train_history_dict', "rb"))
    plot_history(history)
    #save_weights(model)

if __name__ == '__main__':
	main()