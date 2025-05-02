import numpy as np
import tensorflow as tf
from tensorflow.keras import layers , models , datasets
import pickle
import matplotlib.pyplot as plt
import time
import math
from tensorflow.keras.utils import plot_model

#######################################

## saving weights of the model ########

#######################################


def save_weights(model):
    # Get layers
    dw1_layer = model.layers[0]   # DepthwiseConv2D (5x5, input 28x28x1)
    pw1_layer = model.layers[1]    # Conv2D (1x1, 3 filters)
    dw2_layer = model.layers[3]    # DepthwiseConv2D (5x5)
    pw2_layer = model.layers[4]    # Conv2D (1x1, 9 filters)
    dense_layer = model.layers[7]  # Dense (10 units)

    # ---- Extract weights ----
    dw1_weights = dw1_layer.get_weights()[0].squeeze()  # Shape: (5,5)
    dw1_biases = dw1_layer.get_weights()[1]             # Shape: (1,)

    pw1_weights = pw1_layer.get_weights()[0].squeeze(axis=(0,1)).T  # Transpose to (3,1)
    pw1_biases = pw1_layer.get_weights()[1]             # Shape: (3,)

    dw2_weights = dw2_layer.get_weights()[0]            # Shape: (5,5,3,1)
    dw2_weights = dw2_weights.squeeze(axis=-1)          # Shape: (5,5,3)
    dw2_biases = dw2_layer.get_weights()[1]             # Shape: (3,)

    pw2_weights = pw2_layer.get_weights()[0].squeeze(axis=(0,1)).T  # Transpose to (9,3)
    pw2_biases = pw2_layer.get_weights()[1]             # Shape: (9,)

    dense_weights = dense_layer.get_weights()[0].T      # Shape: (10, 144)
    dense_bias = dense_layer.get_weights()[1]           # Shape: (10,)

    def quantize_to_int8(arr):
        max_abs = np.max(np.abs(arr))
        scale = 127.0 / max_abs if max_abs != 0 else 1.0
        return np.clip(np.round(arr * scale), -128, 127).astype(np.int8)

    dw1_weights_int8 = quantize_to_int8(dw1_weights)
    dw1_biases_int8 = quantize_to_int8(dw1_biases)
    pw1_weights_int8 = quantize_to_int8(pw1_weights)
    pw1_biases_int8 = quantize_to_int8(pw1_biases)
    dw2_weights_int8 = quantize_to_int8(dw2_weights)
    dw2_biases_int8 = quantize_to_int8(dw2_biases)
    pw2_weights_int8 = quantize_to_int8(pw2_weights)
    pw2_biases_int8 = quantize_to_int8(pw2_biases)
    dense_weights_int8 = quantize_to_int8(dense_weights)
    dense_bias_int8 = quantize_to_int8(dense_bias)

    with open("conv_weights.h", "w") as f:
        f.write("#ifndef CONV_WEIGHTS_H\n#define CONV_WEIGHTS_H\n")
        f.write('#include <stdint.h>\n\n')

        f.write("// Depthwise 1 (5x5)\n")
        f.write("const int8_t conv1_depthwise_weights[5][5] = {\n")
        for row in dw1_weights_int8:
            f.write("    {%s},\n" % ", ".join(map(str, row)))
        f.write("};\n\n")
        f.write(f"const int8_t conv1_depthwise_bias = {int(dw1_biases_int8[0])};\n\n")

        f.write("// Pointwise 1 (3x1)\n")
        f.write("const int8_t conv1_pointwise_weights[3][1] = {\n")
        for row in pw1_weights_int8:
            f.write("    {%s},\n" % ", ".join(map(str, row)))
        f.write("};\n\n")
        f.write("const int8_t conv1_pointwise_biases[3] = {\n    ")
        f.write(", ".join(map(str, pw1_biases_int8)))
        f.write("\n};\n\n")

        f.write("// Depthwise 2 (5x5x3)\n")
        f.write("const int8_t conv2_depthwise_weights[5][5][3] = {\n")
        for i in range(5):
            f.write("    {\n")
            for j in range(5):
                f.write("        {%s},\n" % ", ".join(str(dw2_weights_int8[i][j][k]) for k in range(3)))
            f.write("    },\n")
        f.write("};\n\n")
        f.write("const int8_t conv2_depthwise_biases[3] = {\n    ")
        f.write(", ".join(map(str, dw2_biases_int8)))
        f.write("\n};\n\n")

        f.write("// Pointwise 2 (9x3)\n")
        f.write("const int8_t conv2_pointwise_weights[9][3] = {\n")
        for row in pw2_weights_int8:
            f.write("    {%s},\n" % ", ".join(map(str, row)))
        f.write("};\n\n")
        f.write("const int8_t conv2_pointwise_biases[9] = {\n    ")
        f.write(", ".join(map(str, pw2_biases_int8)))
        f.write("\n};\n#endif\n")

    with open("dense_weights.h", "w") as f:
        f.write("#ifndef DENSE_WEIGHTS_H\n#define DENSE_WEIGHTS_H\n")
        f.write('#include <stdint.h>\n\n')
        f.write("const int8_t dense_weights[10][144] = {\n")
        for row in dense_weights_int8:
            f.write("    {%s},\n" % ", ".join(map(str, row)))
        f.write("};\n\n")
        f.write("const int8_t dense_bias[10] = {\n    ")
        f.write(", ".join(map(str, dense_bias_int8)))
        f.write("\n};\n#endif\n")

    print("✅ Weights saved to conv_weights.h and dense_weights.h (int8_t format).")



###############################
## plotting and saving graphs
###############################
def plot_history(history: dict) -> None:
    # Summarize history for accuracy.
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
    plt.gca().yaxis.grid(True)
    plt.plot(history['loss'])
    plt.plot(history['val_loss'])
    plt.title('Model loss')
    plt.ylabel('Loss')
    plt.xlabel('Epoch')
    plt.xticks(range(0, 10, 1))
    plt.legend(['Train', 'Validation'], loc='center right')
    plt.savefig('history_loss.png')


def create_model():
    model = models.Sequential([

        layers.DepthwiseConv2D(kernel_size=5 , padding='same' , activation='relu',input_shape= (28,28,1)) ,
        layers.Conv2D(filters=3 , kernel_size=1,activation='relu'),
        layers.MaxPooling2D(pool_size=2),
        layers.DepthwiseConv2D(kernel_size=5,padding='valid',activation='relu',use_bias="True"),
        layers.Conv2D(filters=9,kernel_size=1 , activation='relu'),
        layers.MaxPooling2D(pool_size=2),
        layers.Flatten(),
        layers.Dense(units=10,activation='softmax')

    ])
    model.compile(optimizer='adam', loss='sparse_categorical_crossentropy',metrics=['accuracy'])
    return model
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
