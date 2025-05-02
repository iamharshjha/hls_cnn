#include <hls_stream.h>
#include <hls_math.h>
#include "cnn.hh"
#include "conv_weights.h"
#include "dense_weights.h"

// ReLU Activation
data_t relu(data_t x) {
    return (x > 0) ? x : data_t(0);
}

// Input Processing: normalization and padding
void normalization_and_padding(
    data_t img[IMG_ROWS][IMG_COLS],
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS]
) {
    for (int i = 0; i < PAD_IMG_ROWS; i++) {
        for (int j = 0; j < PAD_IMG_COLS; j++) {
            if (i < PAD || i >= IMG_ROWS + PAD || j < PAD || j >= IMG_COLS + PAD) {
                pad_img[i][j] = data_t(0);
            } else {
                pad_img[i][j] = img[i - PAD][j - PAD] / data_t(255);
            }
        }
    }
}

// Depthwise Convolution (sequential version)
void depthwise_conv(
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS],
    hls::stream<data_t>& dw_stream
) {
    for (int r = 0; r < IMG_ROWS; r++) {
        for (int c = 0; c < IMG_COLS; c++) {
            data_t sum = 0;
            for (int kr = 0; kr < KRN_ROWS; kr++) {
                for (int kc = 0; kc < KRN_COLS; kc++) {
                    sum += pad_img[r + kr][c + kc] * conv_depthwise_weights[kr][kc];
                }
            }
            dw_stream.write(relu(sum));
        }
    }
}

// Pointwise Convolution (sequential version)
// Updated to output into a stream array per filter
void pointwise_conv(
    hls::stream<data_t>& dw_stream,
    hls::stream<data_t> pw_stream[FILTERS]
) {
    for (int r = 0; r < IMG_ROWS; r++) {
        for (int c = 0; c < IMG_COLS; c++) {
            data_t val = dw_stream.read();
            for (int f = 0; f < FILTERS; f++) {
                data_t result = val * conv_pointwise_weights[f] + conv_biases[f];
                pw_stream[f].write(relu(result));
            }
        }
    }
}

// Max Pooling (sequential version)
// Reads from a stream array and writes pooled results into another stream array
void max_pooling(
    hls::stream<data_t> in_stream[FILTERS],
    hls::stream<data_t> pool_stream[FILTERS]
) {
    // Buffer the entire image for each filter from the input stream.
    data_t in_array[FILTERS][IMG_ROWS][IMG_COLS];
    for (int f = 0; f < FILTERS; f++) {
        for (int r = 0; r < IMG_ROWS; r++) {
            for (int c = 0; c < IMG_COLS; c++) {
                in_array[f][r][c] = in_stream[f].read();
            }
        }
    }
    // Apply pooling over the buffered data.
    for (int f = 0; f < FILTERS; f++) {
        for (int r = 0; r < POOL_ROWS; r++) {
            for (int c = 0; c < POOL_COLS; c++) {
                data_t max_val = data_t(-99999);
                for (int pr = 0; pr < POOL_SIZE; pr++) {
                    for (int pc = 0; pc < POOL_SIZE; pc++) {
                        int in_r = r * POOL_SIZE + pr;
                        int in_c = c * POOL_SIZE + pc;
                        if (in_r < IMG_ROWS && in_c < IMG_COLS) {
                            data_t val = in_array[f][in_r][in_c];
                            if (val > max_val)
                                max_val = val;
                        }
                    }
                }
                pool_stream[f].write(max_val);
            }
        }
    }
}

// Flattening (sequential version)
// Reads from pool_stream array and writes sequentially into flat_stream.
void flattening(
    hls::stream<data_t> pool_stream[FILTERS],
    hls::stream<data_t>& flat_stream
) {
    for (int f = 0; f < FILTERS; f++) {
        for (int i = 0; i < POOL_ROWS * POOL_COLS; i++) {
            flat_stream.write(pool_stream[f].read());
        }
    }
}

// Dense Layer with Softmax (sequential version)
void dense_layer_softmax(
    hls::stream<data_t>& flat_stream,
    data_t prediction[DIGITS]
) {
    data_t sum[DIGITS] = {0};

    for (int i = 0; i < FLAT_SIZE; i++) {
        data_t val = flat_stream.read();
        for (int d = 0; d < DIGITS; d++) {
            sum[d] += val * dense_weights[d][i];
        }
    }
    
    // Bias addition
    for (int d = 0; d < DIGITS; d++) {
        sum[d] += dense_bias[d];
    }

    // Softmax calculation: subtract max for numerical stability
    data_t max_val = sum[0];
    for (int d = 1; d < DIGITS; d++) {
        if (sum[d] > max_val)
            max_val = sum[d];
    }
    
    data_t exp_sum = data_t(1e-10);
    data_t exps[DIGITS];
    for (int d = 0; d < DIGITS; d++) {
        exps[d] = hls::exp(sum[d] - max_val);
        exp_sum += exps[d];
    }
    
    for (int d = 0; d < DIGITS; d++) {
        prediction[d] = exps[d] / exp_sum;
    }
}

// Top Function (sequential version) with stream depth directives added
void cnn(
    data_t img[IMG_ROWS][IMG_COLS],
    data_t prediction[DIGITS]
) {
    // Declare streams for inter-function communication
    hls::stream<data_t> dw_stream;
    hls::stream<data_t> pw_stream[FILTERS];
    hls::stream<data_t> pool_stream[FILTERS];
    hls::stream<data_t> flat_stream;

    // Set stream depths to avoid deadlock:
    #pragma HLS STREAM variable=dw_stream depth=784
    #pragma HLS STREAM variable=flat_stream depth=784
    #pragma HLS STREAM variable=pw_stream depth=784
    #pragma HLS STREAM variable=pool_stream depth=196

    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS];

    normalization_and_padding(img, pad_img);
    depthwise_conv(pad_img, dw_stream);
    pointwise_conv(dw_stream, pw_stream);
    max_pooling(pw_stream, pool_stream);
    flattening(pool_stream, flat_stream);
    dense_layer_softmax(flat_stream, prediction);
}
