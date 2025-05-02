import numpy as np
from tensorflow import keras


def generate_matrix_format_dat(n=10):
    (_, _), (x_test, y_test) = keras.datasets.mnist.load_data()

    with open("in.dat", "w") as f_in, open("out.dat", "w") as f_out:
        for i in range(n):
            img = x_test[i]
            label = y_test[i]

            for row in img:
                row_str = " ".join(str(int(pixel)) for pixel in row)
                f_in.write(row_str + "\n")

            f_in.write("\n")  # Separate images
            f_out.write(f"{label}\n")

    print(f"✅ Generated 10 MNIST images in matrix format (28x28) into in.dat and labels in out.dat.")


generate_matrix_format_dat()
