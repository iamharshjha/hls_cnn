import numpy as np
from tensorflow import keras
from utility import (
    loadWeightsFromJson,
    DEPTHWISE_SEP,
    RELU,
    MAXPOOLING,
    flatten,
    DENSE,
    SOFTMAX
)


def loadLayerBlock1():
    # First conv block: load depthwise, pointwise weights and biases.
    dw1_weights = loadWeightsFromJson('weights/dw1_weights.json')
    pw1_weights = loadWeightsFromJson('weights/pw1_weights.json')
    pw1_biases = loadWeightsFromJson('weights/dw1_biases.json')
    return [dw1_weights, pw1_weights, pw1_biases]


def loadLayerBlock2():
    # Second conv block.
    dw2_weights = loadWeightsFromJson('weights/dw2_weights.json')
    pw2_weights = loadWeightsFromJson('weights/pw2_weights.json')
    pw2_biases = loadWeightsFromJson('weights/dw2_biases.json')
    return [dw2_weights, pw2_weights, pw2_biases]


def loadDenseBlock():
    # Dense layer: combine weight matrix and bias vector.
    dense_weights = loadWeightsFromJson('weights/dense_weights.json')
    dense_biases = loadWeightsFromJson('weights/dense_biases.json')
    return [dense_weights, dense_biases]


def loadModel():
    # Load the Keras model for reference (optional).
    model = keras.models.load_model('model.h5', compile=True)
    return model


def getTestSample():
    # Load MNIST test data and pick one sample (here sample index 0).
    (x_train, y_train), (x_test, y_test) = keras.datasets.mnist.load_data()
    x_test = np.expand_dims(x_test, -1)  # shape: (num_samples, 28, 28, 1)
    sample = x_test[0].reshape([1, 28, 28, 1])
    label = y_test[0]
    return sample, label


def expectedAnswer(model, sample):
    pred = model.predict(sample)
    print("Keras predicted output:", pred)


def actualAnswer(block1, block2, denseBlock, sample):
    # Custom inference using our defined functions.
    # First convolution block:
    #   Input: 28x28x1; Depthwise: 5x5 produces 24x24 maps;
    #   then pointwise produces 3 channels.
    out0 = DEPTHWISE_SEP(sample[0], (28, 28, 1), block1, (5, 5, 1, 1), (1, 1, 1, 3))
    out0_relu = RELU(out0, (24, 24, 3))
    out1 = MAXPOOLING(out0_relu, (24, 24, 3), (2, 2))  # -> 12x12x3

    # Second convolution block:
    #   Input: 12x12x3; Depthwise: 5x5 produces 8x8 maps;
    #   then pointwise produces 9 channels.
    out2 = DEPTHWISE_SEP(out1, (12, 12, 3), block2, (5, 5, 3, 3), (1, 1, 3, 9))
    out2_relu = RELU(out2, (8, 8, 9))
    out3 = MAXPOOLING(out2_relu, (8, 8, 9), (2, 2))  # -> 4x4x9

    # Flatten and feed to dense layer.
    flat = flatten(out3)
    dense_out = DENSE(flat, denseBlock, (144, 10))

    # Softmax and predicted class.
    output = SOFTMAX(dense_out)
    pred_class = output.index(max(output))
    return pred_class


def main():
    # Optionally load reference Keras model.
    model = loadModel()
    block1 = loadLayerBlock1()
    block2 = loadLayerBlock2()
    denseBlock = loadDenseBlock()

    sample, label = getTestSample()
    print("Actual label:", label)

    expectedAnswer(model, sample)
    custom_pred = actualAnswer(block1, block2, denseBlock, sample)
    print("Custom predicted class:", custom_pred)


if __name__ == "__main__":
    main()
