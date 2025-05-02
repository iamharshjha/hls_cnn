#include <hls_stream.h>
#include <hls_math.h>
#include <limits>
#include "cnn.hh"
#include "conv_weights.h"
#include "dense_weights.h"

// ReLU Activation
data_t relu(data_t x) {
    return (x > 0) ? x : data_t(0);
}

// Input Processing: Normalization and Padding
void normalization_and_padding(
    data_t img[IMG_ROWS][IMG_COLS],
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS]
) {
    for (int i = 0; i < PAD_IMG_ROWS; i++) {
        for (int j = 0; j < PAD_IMG_COLS; j++) {
            if (i < PAD1 || i >= IMG_ROWS + PAD1 || j < PAD1 || j >= IMG_COLS + PAD1) {
                pad_img[i][j] = data_t(0);
            } else {
                // Normalize using floating-point arithmetic then quantize (scale to range 0 to 127)
                float norm_val = ((float)img[i - PAD1][j - PAD1]) / 255.0f;
                pad_img[i][j] = (data_t)(norm_val * 127.0f);
            }
        }
    }
}

// Block 1: Depthwise Convolution for Block 1
void depthwise_conv1(
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS],
    data_t out_feature_map[IMG_ROWS][IMG_COLS]
) {
    for (int i = 0; i < IMG_ROWS; i++) {
        for (int j = 0; j < IMG_COLS; j++) {
            acc_t sum = 0;
            for (int ki = 0; ki < KRN1_SIZE; ki++) {
                for (int kj = 0; kj < KRN1_SIZE; kj++) {
                    sum += pad_img[i + ki][j + kj] * conv1_depthwise_weights[ki][kj];
                }
            }
            out_feature_map[i][j] = relu(sum + conv1_depthwise_bias);
        }
    }
}

// Block 1: Pointwise Convolution for Block 1
// Original code expected conv1_pointwise_weights as [3][1], but it is defined as [1][3].
// We now access the weight as conv1_pointwise_weights[0][f].
void pointwise_conv1(
    data_t in_feature_map[IMG_ROWS][IMG_COLS],
    data_t out_feature_map[IMG_ROWS][IMG_COLS][FILTERS1]
) {
    for (int i = 0; i < IMG_ROWS; i++) {
        for (int j = 0; j < IMG_COLS; j++) {
            for (int f = 0; f < FILTERS1; f++) {
                acc_t sum = in_feature_map[i][j] * conv1_pointwise_weights[0][f];
                out_feature_map[i][j][f] = relu(sum + conv1_pointwise_biases[f]);
            }
        }
    }
}

// Block 1: Max Pooling for Block 1
void max_pooling1(
    data_t in_feature_map[IMG_ROWS][IMG_COLS][FILTERS1],
    data_t out_feature_map[POOL1_ROWS][POOL1_COLS][FILTERS1]
) {
    for (int f = 0; f < FILTERS1; f++) {
        for (int i = 0; i < POOL1_ROWS; i++) {
            for (int j = 0; j < POOL1_COLS; j++) {
                data_t max_val = std::numeric_limits<data_t>::min();
                for (int m = 0; m < POOL1_SIZE; m++) {
                    for (int n = 0; n < POOL1_SIZE; n++) {
                        int r = i * POOL1_SIZE + m;
                        int c = j * POOL1_SIZE + n;
                        if (r < IMG_ROWS && c < IMG_COLS) {
                            data_t val = in_feature_map[r][c][f];
                            if (val > max_val)
                                max_val = val;
                        }
                    }
                }
                out_feature_map[i][j][f] = max_val;
            }
        }
    }
}

// Block 2: Depthwise Convolution for Block 2
// Input: [POOL1_ROWS][POOL1_COLS][FILTERS1] = [14][14][3]
// Output: [CONV2_ROWS][CONV2_COLS][FILTERS1] = [10][10][3]
void depthwise_conv2(
    data_t in_feature_map[POOL1_ROWS][POOL1_COLS][FILTERS1],
    data_t out_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS1]
) {
    for (int ch = 0; ch < FILTERS1; ch++) {
        for (int i = 0; i < CONV2_ROWS; i++) {
            for (int j = 0; j < CONV2_COLS; j++) {
                acc_t sum = 0;
                for (int ki = 0; ki < KRN2_SIZE; ki++) {
                    for (int kj = 0; kj < KRN2_SIZE; kj++) {
                        sum += in_feature_map[i + ki][j + kj][ch] * conv2_depthwise_weights[ki][kj][ch];
                    }
                }
                out_feature_map[i][j][ch] = relu(sum + conv2_depthwise_biases[ch]);
            }
        }
    }
}

// Block 2: Pointwise Convolution for Block 2
// Original code expected conv2_pointwise_weights as [9][3], but it is defined as [3][9].
// We now access the weights using conv2_pointwise_weights[ch][f].
void pointwise_conv2(
    data_t in_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS1],
    data_t out_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS2]
) {
    for (int i = 0; i < CONV2_ROWS; i++) {
        for (int j = 0; j < CONV2_COLS; j++) {
            for (int f = 0; f < FILTERS2; f++) {
                acc_t sum = 0;
                for (int ch = 0; ch < FILTERS1; ch++) {
                    sum += in_feature_map[i][j][ch] * conv2_pointwise_weights[ch][f];
                }
                out_feature_map[i][j][f] = relu(sum + conv2_pointwise_biases[f]);
            }
        }
    }
}

// Block 2: Max Pooling for Block 2
void max_pooling2(
    data_t in_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS2],
    data_t out_feature_map[POOL2_ROWS][POOL2_COLS][FILTERS2]
) {
    for (int f = 0; f < FILTERS2; f++) {
        for (int i = 0; i < POOL2_ROWS; i++) {
            for (int j = 0; j < POOL2_COLS; j++) {
                data_t max_val = std::numeric_limits<data_t>::min();
                for (int m = 0; m < POOL2_SIZE; m++) {
                    for (int n = 0; n < POOL2_SIZE; n++) {
                        int r = i * POOL2_SIZE + m;
                        int c = j * POOL2_SIZE + n;
                        if (r < CONV2_ROWS && c < CONV2_COLS) {
                            data_t val = in_feature_map[r][c][f];
                            if (val > max_val)
                                max_val = val;
                        }
                    }
                }
                out_feature_map[i][j][f] = max_val;
            }
        }
    }
}

// Flattening: Rearranges the output of Block 2 into a 1D vector of size FLAT_SIZE (225)
void flattening(
    data_t in_feature_map[POOL2_ROWS][POOL2_COLS][FILTERS2],
    data_t flat[FLAT_SIZE]
) {
    int idx = 0;
    for (int f = 0; f < FILTERS2; f++) {
        for (int i = 0; i < POOL2_ROWS; i++) {
            for (int j = 0; j < POOL2_COLS; j++) {
                flat[idx++] = in_feature_map[i][j][f];
            }
        }
    }
}

// Dense Layer with Softmax
void dense_layer_softmax(
    data_t flat[FLAT_SIZE],
    data_t prediction[DIGITS]
) {
    acc_t logits[DIGITS] = {0};
    for (int d = 0; d < DIGITS; d++) {
        for (int i = 0; i < FLAT_SIZE; i++) {
            logits[d] += flat[i] * dense_weights[d][i];
        }
        logits[d] += dense_bias[d];
    }

    // Find maximum logit for numerical stability
    acc_t max_val = logits[0];
    for (int d = 1; d < DIGITS; d++) {
        if (logits[d] > max_val)
            max_val = logits[d];
    }

    float exp_sum = 1e-6f;
    float exps[DIGITS];
    for (int d = 0; d < DIGITS; d++) {
        exps[d] = hls::exp((float)(logits[d] - max_val));
        exp_sum += exps[d];
    }

    for (int d = 0; d < DIGITS; d++) {
        // Scale softmax probabilities to the 0-127 range and cast to data_t.
        prediction[d] = (data_t)(exps[d] / exp_sum * 127.0f);
    }
}

// Top-level CNN function
void cnn(data_t img[IMG_ROWS][IMG_COLS], data_t prediction[DIGITS]) {
    // ----- Block 1 -----
    data_t pad1[PAD_IMG_ROWS][PAD_IMG_COLS];
    data_t dw1_out[IMG_ROWS][IMG_COLS];
    data_t pw1_out[IMG_ROWS][IMG_COLS][FILTERS1];
    data_t pool1_out[POOL1_ROWS][POOL1_COLS][FILTERS1];

    normalization_and_padding(img, pad1);
    depthwise_conv1(pad1, dw1_out);
    pointwise_conv1(dw1_out, pw1_out);
    max_pooling1(pw1_out, pool1_out);

    // ----- Block 2 -----
    data_t dw2_out[CONV2_ROWS][CONV2_COLS][FILTERS1];
    depthwise_conv2(pool1_out, dw2_out);

    data_t pw2_out[CONV2_ROWS][CONV2_COLS][FILTERS2];
    pointwise_conv2(dw2_out, pw2_out);

    data_t pool2_out[POOL2_ROWS][POOL2_COLS][FILTERS2];
    max_pooling2(pw2_out, pool2_out);

    // ----- Flatten and Dense Layer -----
    data_t flat[FLAT_SIZE];
    flattening(pool2_out, flat);
    dense_layer_softmax(flat, prediction);
}
