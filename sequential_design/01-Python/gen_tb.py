import numpy as np
from tensorflow.keras.models import load_model

def save_weights_to_header(model_path, output_path="weights.h"):
    model = load_model(model_path)

    # Extract weights
    sepconv = model.layers[0]
    dw_kernel, pw_kernel, conv_biases = sepconv.get_weights()  # dw: (7,7,1,1), pw: (1,1,1,4), biases: (4,)
    dense = model.layers[3]
    dense_weights, dense_biases = dense.get_weights()           # dense_weights: (784,10), dense_biases: (10,)

    with open(output_path, "w") as f:
        f.write("#pragma once\n")
        f.write("#include <vector>\n\n")
        f.write("using namespace std;\n\n")

        # Depthwise kernel
        f.write("const vector<vector<vector<vector<float>>>> depthwise_kernel = {\n")
        for kx in range(7):
            f.write("  {\n")
            for ky in range(7):
                f.write("    { {")
                for ch in range(1):
                    f.write(f"{dw_kernel[kx,ky,ch,0]:.8f}")
                f.write("} },\n")
            f.write("  },\n")
        f.write("};\n\n")

        # Pointwise kernel
        f.write("const vector<vector<vector<vector<float>>>> pointwise_kernel = {\n")
        f.write("  {\n")
        f.write("    {\n")
        f.write("      {")
        for oc in range(4):
            f.write(f"{pw_kernel[0,0,0,oc]:.8f}")
            if oc != 3:
                f.write(", ")
        f.write("}\n")
        f.write("      }\n")
        f.write("    }\n")
        f.write("  }\n")
        f.write("};\n\n")

        # Conv biases
        f.write("const vector<float> conv_biases = {")
        for i in range(4):
            f.write(f"{conv_biases[i]:.8f}")
            if i != 3:
                f.write(", ")
        f.write("};\n\n")

        # Dense weights (stored as [10][784] for C++ inner_product compatibility)
        f.write("const vector<vector<float>> dense_weights = {\n")
        for i in range(10):
            f.write("  {")
            for j in range(784):
                f.write(f"{dense_weights[j, i]:.8f}")
                if j != 783:
                    f.write(", ")
            f.write("}")
            if i != 9:
                f.write(",\n")
            else:
                f.write("\n")
        f.write("};\n\n")

        # Dense biases
        f.write("const vector<float> dense_biases = {")
        for i in range(10):
            f.write(f"{dense_biases[i]:.8f}")
            if i != 9:
                f.write(", ")
        f.write("};\n")

if __name__ == "__main__":
    # Replace with your model file if needed
    save_weights_to_header("model.h5", "weights.h")
