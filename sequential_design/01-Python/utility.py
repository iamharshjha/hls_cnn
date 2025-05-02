import numpy as np
import math

def print_3d_tensor(name, tensor, max_rows=2, max_cols=2):
    arr = np.array(tensor)
    print(f"\n{name} (first {max_rows}x{max_cols}):")
    for y in range(min(arr.shape[0], max_rows)):
        for x in range(min(arr.shape[1], max_cols)):
            print("  [", " ".join(f"{v:.6f}" for v in arr[y, x]), "]")
    print()

def print_vector(name, vector, max_elements=5):
    arr = np.array(vector)
    print(f"\n{name} (first {max_elements} elements):\n[", end="")
    for i, v in enumerate(arr[:max_elements]):
        print(f"{v:.6f}", end=", " if i < min(len(arr), max_elements)-1 else "")
    if len(arr) > max_elements:
        print(" ...", end="")
    print("]\n")

def pad_input(image, pad_size):
    h, w, c = len(image), len(image[0]), len(image[0][0])
    new_h, new_w = h + 2 * pad_size, w + 2 * pad_size
    padded_image = [[[0 for _ in range(c)] for _ in range(new_w)] for _ in range(new_h)]
    for i in range(h):
        for j in range(w):
            for k in range(c):
                padded_image[i + pad_size][j + pad_size][k] = image[i][j][k]
    return padded_image

def RELU(image, shape):
    width, height, channels = shape
    output = np.zeros((height, width, channels))
    for y in range(height):
        for x in range(width):
            for z in range(channels):
                val = image[x][y][z]
                output[y][x][z] = val if val > 0 else 0
    print_3d_tensor("3. After ReLU Activation", output)
    return output.tolist()

def SOFTMAX(image):
    max_value = max(image)
    exps = [math.exp(pxi - max_value) for pxi in image]
    expSum = sum(exps)
    output = [ei / expSum for ei in exps]
    print_vector("6. Final Softmax Probabilities", output, 10)
    print("Predicted class:", np.argmax(output))
    return output

def MAXPOOLING(input_img, shape, poolSize):
    width, height, channels = shape
    pxsize, pysize = poolSize
    output = np.zeros((width // pxsize, height // pysize, channels))
    for y in range(0, height, pysize):
        for x in range(0, width, pxsize):
            for ch in range(channels):
                max_val = float('-inf')
                for py in range(pysize):
                    for px in range(pxsize):
                        if (x + px) < width and (y + py) < height:
                            max_val = max(max_val, input_img[y + py][x + px][ch])
                output[y // pysize][x // pxsize][ch] = max_val
    print_3d_tensor("4. After Max Pooling", output)
    return output.tolist()

def flatten(inputImage):
    arr = np.array(inputImage)
    flat = arr.flatten().tolist()
    print_vector("5. Flattened Output", flat, 10)
    return flat

def DENSE(inputimg, weights, shape):
    inlen, outlen = shape
    mulWeights = weights[0]
    biasWeights = weights[1]
    output = np.zeros(outlen)
    for i in range(outlen):
        sum_value = 0
        for y in range(inlen):
            sum_value += inputimg[y] * mulWeights[y][i]
        sum_value += biasWeights[i]
        output[i] = sum_value
    print_vector("5. Dense Layer Output", output, 10)
    return output.tolist()

def DEPTHWISE_SEP(inputImage, inputShape, layer, kernelShape, pointwise_shape):
    width = inputShape[0]
    height = inputShape[1]
    channelIn = inputShape[2]
    depthwise_kernel = layer[0]
    pointwise_kernel = layer[1]
    bias = layer[2]
    kxSize = kernelShape[0]
    kySize = kernelShape[1]
    channelOut = pointwise_shape[3]
    # === Step 1: Depthwise Convolution ===
    depthwise_output = np.zeros((width - kxSize + 1, height - kySize + 1, channelIn))
    for y in range(height - kySize + 1):
        for x in range(width - kxSize + 1):
            for chIn in range(channelIn):
                for ky in range(kySize):
                    for kx in range(kxSize):
                        if ((y + ky) >= height) or ((x + kx) >= width):
                            continue
                        kr = depthwise_kernel[kx][ky][chIn][0]
                        px = inputImage[x + kx][y + ky][chIn]
                        depthwise_output[x][y][chIn] += kr * px
    print_3d_tensor("1. Depthwise Separable Conv Output", depthwise_output)
    # === Step 2: Pointwise Convolution ===
    pointwise_output = np.zeros((width - kxSize + 1, height - kySize + 1, channelOut))
    for y in range(depthwise_output.shape[0]):
        for x in range(depthwise_output.shape[1]):
            for chOut in range(channelOut):
                for chIn in range(channelIn):
                    kr = pointwise_kernel[0][0][chIn][chOut]
                    px = depthwise_output[x][y][chIn]
                    pointwise_output[x][y][chOut] += kr * px
    pointwise_output += bias
    print_3d_tensor("2. Pointwise Conv Output", pointwise_output)
    return pointwise_output.tolist()

# Example usage (replace with your actual pipeline)
if __name__ == "__main__":
    # Dummy input for demonstration (28x28x1)
    img = np.zeros((28,28,1)).tolist()
    padded = pad_input(img, 3)
    # Dummy weights for demonstration
    sepconv_weights = [
        np.random.randn(7,7,1,1).tolist(),
        np.random.randn(1,1,1,4).tolist(),
        np.random.randn(4).tolist()
    ]
    dense_weights = [
        np.random.randn(784,10).tolist(),
        np.random.randn(10).tolist()
    ]
    sepconv_out = DEPTHWISE_SEP(padded, (34,34,1), sepconv_weights, (7,7,1,1), (1,1,1,4))
    relu_out = RELU(sepconv_out, (28,28,4))
    pool_out = MAXPOOLING(relu_out, (28,28,4), (2,2))
    flat = flatten(pool_out)
    dense_out = DENSE(flat, dense_weights, (784,10))
    softmax_out = SOFTMAX(dense_out)
