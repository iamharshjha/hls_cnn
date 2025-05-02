import numpy as np
import math
import json


def loadWeightsFromJson(path: str) -> list:
    with open(path, 'r') as fp:
        data = json.load(fp)
    return data


def RELU(image: list, shape: tuple) -> list:
    width, height, channels = shape
    output = np.zeros((width, height, channels))
    for x in range(width):
        for y in range(height):
            for ch in range(channels):
                val = image[x][y][ch]
                output[x][y][ch] = val if val > 0 else 0
    return output.tolist()


def SOFTMAX(vector: list) -> list:
    max_val = max(vector)
    exps = [math.exp(x - max_val) for x in vector]
    sum_exps = sum(exps)
    return [exp_val / sum_exps for exp_val in exps]


def MAXPOOLING(input_img: list, shape: tuple, poolSize: tuple) -> list:
    width, height, channels = shape
    poolW, poolH = poolSize
    out_width = width // poolW
    out_height = height // poolH
    output = np.zeros((out_width, out_height, channels))
    for x in range(0, width, poolW):
        for y in range(0, height, poolH):
            for ch in range(channels):
                window_vals = []
                for dx in range(poolW):
                    for dy in range(poolH):
                        if (x + dx < width) and (y + dy < height):
                            window_vals.append(input_img[x + dx][y + dy][ch])
                output[x // poolW][y // poolH][ch] = max(window_vals)
    return output.tolist()


def flatten(input_img: list) -> list:
    return np.array(input_img).flatten().tolist()


def DENSE(input_vec: list, weights: list, shape: tuple) -> list:
    in_len, out_len = shape
    weight_matrix = weights[0]
    bias = weights[1]
    output = np.zeros(out_len)
    for i in range(out_len):
        acc = 0
        for j in range(in_len):
            acc += input_vec[j] * weight_matrix[j][i]
        output[i] = acc + bias[i]
    return output.tolist()


def DEPTHWISE_SEP(inputImage: list, inputShape: tuple, layer: list,
                  kernelShape: tuple, pointwise_shape: tuple) -> list:
    """
    Implements depthwise separable convolution.

    inputImage: 3D list with shape (width, height, channels)
    layer: list [depthwise_kernel, pointwise_kernel, bias]
    kernelShape: expected shape for depthwise kernel: (kx, ky, channel_in, 1)
    pointwise_shape: expected shape for pointwise kernel: (1, 1, channel_in, channel_out)
    """
    # Extract raw kernels and bias.
    depthwise_kernel = layer[0]
    pointwise_kernel = layer[1]
    bias = layer[2]

    # Convert and reshape the depthwise kernel to 4D.
    d_kernel = np.array(depthwise_kernel)
    if d_kernel.ndim == 2:
        kx, ky = d_kernel.shape
        d_kernel = d_kernel.reshape(kx, ky, 1, 1)
    elif d_kernel.ndim == 3:
        kx, ky, ch_in = d_kernel.shape
        d_kernel = d_kernel.reshape(kx, ky, ch_in, 1)
    # Otherwise, assume it's already 4D.

    # Convert and reshape the pointwise kernel to 4D.
    p_kernel = np.array(pointwise_kernel)
    if p_kernel.ndim == 1:
        p_kernel = p_kernel.reshape(1, 1, 1, p_kernel.shape[0])
    elif p_kernel.ndim == 2:
        # If the first dimension is larger than the second, assume it's transposed.
        if p_kernel.shape[0] > p_kernel.shape[1]:
            p_kernel = p_kernel.T
        p_kernel = p_kernel.reshape(1, 1, p_kernel.shape[0], p_kernel.shape[1])
    # Otherwise, assume it's already 4D.

    # Debug prints (if needed):
    # print("Depthwise kernel shape:", d_kernel.shape)
    # print("Pointwise kernel shape:", p_kernel.shape)

    width, height, ch_in = inputShape
    kx, ky, _, _ = kernelShape
    ch_out = pointwise_shape[3]

    out_width = width - kx + 1
    out_height = height - ky + 1

    # --- Depthwise Convolution ---
    depthwise_output = np.zeros((out_width, out_height, ch_in))
    for x in range(out_width):
        for y in range(out_height):
            for c in range(ch_in):
                acc = 0
                for i in range(kx):
                    for j in range(ky):
                        kernel_val = d_kernel[i][j][c][0]
                        input_val = inputImage[x + i][y + j][c]
                        acc += kernel_val * input_val
                depthwise_output[x][y][c] = acc

    # --- Pointwise Convolution (1x1 convolution) ---
    pointwise_output = np.zeros((out_width, out_height, ch_out))
    for x in range(out_width):
        for y in range(out_height):
            for out_c in range(ch_out):
                acc = 0
                for c in range(ch_in):
                    kernel_val = p_kernel[0][0][c][out_c]
                    acc += depthwise_output[x][y][c] * kernel_val
                pointwise_output[x][y][out_c] = acc

    # Adjust bias shape if necessary.
    bias_arr = np.array(bias)
    if bias_arr.ndim == 0:
        bias_arr = np.array([float(bias)])  # single bias
    if bias_arr.shape[0] != ch_out:
        # For example, if bias shape equals ch_in and ch_out is a multiple of ch_in, replicate.
        if bias_arr.shape[0] == ch_in and (ch_out % ch_in == 0):
            factor = ch_out // ch_in
            bias_arr = np.repeat(bias_arr, factor)
        else:
            # Otherwise, use zeros as fallback.
            bias_arr = np.zeros(ch_out)
    # Add bias with proper broadcasting.
    pointwise_output += bias_arr.reshape((1, 1, ch_out))
    return pointwise_output.tolist()
