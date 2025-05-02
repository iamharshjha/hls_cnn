import numpy as np
import json
from utility import *
from tensorflow import keras


def loadWeightsFromJson(path: str) -> list:
    with open(path, 'r') as fp:
        data = json.load(fp)
    return data


def loadLayers():
    layer0_sepconv_weights = loadWeightsFromJson('weights/layer0_sepconv.json')
    layer3_dense_weights = loadWeightsFromJson('weights/layer3_dense.json')
    return layer0_sepconv_weights, layer3_dense_weights


def loadModel():
    model = keras.models.load_model('model.h5', compile=True)
    return model


def load_raw_image(path: str):
    with open(path, 'rb') as f:
        buffer = f.read()
    # Read 28x28 grayscale image
    img = np.frombuffer(buffer, dtype=np.uint8).reshape(28, 28, 1).astype(np.float32) / 255.0
    return img


def actualAnswer(sepconv_weights, dense_weights, testModel):
    # Apply SeparableConv2D manually
    img = pad_input(testModel[0], 3)
    sepconv_out = DEPTHWISE_SEP(img, (34, 34, 1),
                                sepconv_weights, (7, 7, 1, 1), (1, 1, 1, 4))
    relu_out = RELU(sepconv_out, (28, 28, 4))
    pool_out = MAXPOOLING(relu_out, (28, 28, 4), (2, 2))
    flat = flatten(pool_out)
    dense_out = DENSE(flat, dense_weights, (784, 10))
    output = SOFTMAX(dense_out)
    max_index = output.index(max(output))
    return max_index


def main():
    model = loadModel()
    sepconv_weights, dense_weights = loadLayers()

    # Load custom .raw image
    raw_image = load_raw_image('test_image4.raw')

    # Create test model format (batch of 1)
    testModel = np.expand_dims(raw_image, axis=0)  # Shape becomes [1, 28, 28, 1]

    # Get prediction
    ans = actualAnswer(sepconv_weights, dense_weights, testModel)

    # Display results
    print("\n====== Prediction Results ======")
    print("Predicted label:", ans)

    # Optional: Compare with model prediction
    expected = model.predict(testModel)
    print("\nModel verification:")
    print("Keras model prediction:", np.argmax(expected))
    print("Probabilities:", expected[0])


if __name__ == "__main__":
    main()
