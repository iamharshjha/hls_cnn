import tensorflow as tf
from tensorflow.keras import layers, models
import matplotlib.pyplot as plt
import numpy as np


# Function to create model with variable kernel sizes
def create_model(kernel_size):
    return models.Sequential([
        layers.DepthwiseConv2D(kernel_size=kernel_size, padding='same', activation='relu', input_shape=(28, 28, 1)),
        layers.Conv2D(filters=3, kernel_size=1, activation='relu'),
        layers.MaxPooling2D(pool_size=2),
        layers.DepthwiseConv2D(kernel_size=kernel_size, padding='valid', activation='relu', use_bias="True"),
        layers.Conv2D(filters=9, kernel_size=1, activation='relu'),
        layers.MaxPooling2D(pool_size=2),
        layers.Flatten(),
        layers.Dense(units=10, activation='softmax')
    ])


# Load and preprocess MNIST data
(x_train, y_train), (x_test, y_test) = tf.keras.datasets.mnist.load_data()
x_train = x_train[..., np.newaxis].astype("float32") / 255.0
x_test = x_test[..., np.newaxis].astype("float32") / 255.0

# Experiment parameters
kernel_sizes = [3, 5, 7, 9]
accuracies = []
params = []

# Train models and collect data
for size in kernel_sizes:
    # Create and compile model
    model = create_model(size)
    model.compile(optimizer='adam',
                  loss='sparse_categorical_crossentropy',
                  metrics=['accuracy'])

    # Train model
    model.fit(x_train, y_train, epochs=3, batch_size=10, validation_split=0.2, verbose=1)

    # Evaluate and store results
    test_loss, test_acc = model.evaluate(x_test, y_test, verbose=1)
    accuracies.append(test_acc)
    params.append(model.count_params())

    print(f"Kernel {size}x{size} - Accuracy: {test_acc:.4f}, Params: {model.count_params()}")

# Plot results
plt.figure(figsize=(12, 5))

plt.subplot(1, 2, 1)
plt.plot(kernel_sizes, accuracies, 'bo-')
plt.xlabel('Kernel Size')
plt.ylabel('Test Accuracy')
plt.title('Accuracy vs Kernel Size')

plt.subplot(1, 2, 2)
plt.plot(kernel_sizes, params, 'rs--')
plt.xlabel('Kernel Size')
plt.ylabel('Number of Parameters')
plt.title('Model Size vs Kernel Size')

plt.tight_layout()
plt.savefig('kernel_analysis.png')
plt.show()
