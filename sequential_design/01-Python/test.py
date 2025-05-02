import numpy as np
from tensorflow.keras.models import load_model


def test_model_with_cpp_input(model_path, raw_image_path):
    # 1. Load trained model
    model = load_model(model_path)

    # 2. Load raw image (same as C++ input)
    with open(raw_image_path, 'rb') as f:
        img = np.frombuffer(f.read(), dtype=np.uint8).reshape(28, 28, 1).astype('float32') / 255.0

    # 3. Add batch dimension
    img = np.expand_dims(img, axis=0)

    # 4. Get predictions
    probs = model.predict(img)[0]
    pred = np.argmax(probs)

    # 5. Print formatted results
    print("Python Model Results:")
    print(f"Predicted digit: {pred}")
    print("Probabilities:")
    for i, p in enumerate(probs):
        print(f"{i}: {p:.8f}")


if __name__ == "__main__":
    # Configure these paths
    MODEL_PATH = "model.h5"  # Path to your saved Keras model
    RAW_IMAGE_PATH = "test_image5.raw"  # Same image used in C++ code

    test_model_with_cpp_input(MODEL_PATH, RAW_IMAGE_PATH)
