import numpy as np
from tensorflow.keras.datasets import mnist

# Load MNIST data using TensorFlow
(x_train, y_train), (x_test, y_test) = mnist.load_data()

# Extract first 100 samples and labels from test set
images = x_test[:100].astype(np.uint8)    # shape (100, 28, 28)
labels = y_test[:100].astype(np.uint8)    # shape (100,)

# Save images to single raw file (28x28x100 = 78400 bytes)
images.tofile("mnist_100.raw")

# Save labels to text file (one label per line)
np.savetxt("mnist_100_labels.txt", labels, fmt='%d')

print(f"\nGenerated files:\n- mnist_100.raw ({100*28*28} bytes)")
print(f"- mnist_100_labels.txt (100 labels)")

# Verify
print("First 5 labels:", ", ".join(map(str, labels[:5])))
