#include "cnn.hh"
#include <hls_math.h>
#include "conv_weights.h"
#include "dense_weights.h"

data_t relu(data_t x) { return (x > 0) ? x : data_t(0); }

void normalization_and_padding(
    data_t img[IMG_ROWS][IMG_COLS],
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS][1])
{
    // Initialize padding with explicit separate loops
    for (int i = 0; i < PAD_IMG_ROWS; i++) {
        for (int j = 0; j < PAD_IMG_COLS; j++) {
            pad_img[i][j][0] = 0;
        }
    }

    // Original image insertion
    for (int i = 0; i < IMG_ROWS; i++) {
        for (int j = 0; j < IMG_COLS; j++) {
            pad_img[i + PAD][j + PAD][0] = img[i][j];
        }
    }
}

void depthwise_conv(
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS][1],
    data_t dw_out[IMG_ROWS][IMG_COLS][1])
{
    for (int y = 0; y < IMG_ROWS; y++) {
        for (int x = 0; x < IMG_COLS; x++) {
            data_t sum = 0;
            for (int ky = 0; ky < KRN_ROWS; ky++) {
                for (int kx = 0; kx < KRN_COLS; kx++) {
                    #pragma HLS PROTOCOL // Forces sequential execution
                    sum += pad_img[y + ky][x + kx][0] *
                           conv_depthwise_weights[kx][ky];
                }
            }
            dw_out[y][x][0] = sum;
        }
    }
}

void pointwise_conv(
    data_t dw_out[IMG_ROWS][IMG_COLS][1],
    data_t pw_out[IMG_ROWS][IMG_COLS][FILTERS])
{
    for (int y = 0; y < IMG_ROWS; y++) {
        for (int x = 0; x < IMG_COLS; x++) {
            for (int f = 0; f < FILTERS; f++) {
                #pragma HLS PROTOCOL // Prevents parallel filter processing
                data_t sum = dw_out[y][x][0] * conv_pointwise_weights[f];
                pw_out[y][x][f] = relu(sum + conv_biases[f]);
            }
        }
    }
}

void max_pooling(
    data_t pw_out[IMG_ROWS][IMG_COLS][FILTERS],
    data_t pool_out[POOL_ROWS][POOL_COLS][FILTERS])
{
    for (int f = 0; f < FILTERS; f++) {
        for (int y = 0; y < POOL_ROWS; y++) {
            for (int x = 0; x < POOL_COLS; x++) {
                data_t max_val = -999999;
                for (int py = 0; py < POOL_SIZE; py++) {
                    for (int px = 0; px < POOL_SIZE; px++) {
                        #pragma HLS PROTOCOL // Sequential pooling
                        int orig_y = y*POOL_SIZE + py;
                        int orig_x = x*POOL_SIZE + px;
                        if (orig_y < IMG_ROWS && orig_x < IMG_COLS) {
                            data_t val = pw_out[orig_y][orig_x][f];
                            if (val > max_val) max_val = val;
                        }
                    }
                }
                pool_out[y][x][f] = max_val;
            }
        }
    }
}

void flattening(
    data_t pool_out[POOL_ROWS][POOL_COLS][FILTERS],
    data_t flat_out[FLAT_SIZE])
{
    int idx = 0;
    for (int f = 0; f < FILTERS; f++) {
        for (int y = 0; y < POOL_ROWS; y++) {
            for (int x = 0; x < POOL_COLS; x++) {
                #pragma HLS PROTOCOL // Sequential flattening
                flat_out[idx++] = pool_out[y][x][f];
            }
        }
    }
}

void dense_layer_softmax(data_t flat_out[FLAT_SIZE], data_t prediction[DIGITS]) {
    data_t max_val = -999999;
    data_t dense_out[DIGITS] = {0};

    // Sequential dense layer
    for (int d = 0; d < DIGITS; d++) {
        data_t sum = dense_bias[d];
        for (int i = 0; i < FLAT_SIZE; i++) {
            #pragma HLS PROTOCOL // No parallel multiply-accumulate
            sum += flat_out[i] * dense_weights[d][i];
        }
        dense_out[d] = sum;
        if (sum > max_val) max_val = sum;
    }

    // Softmax with forced sequential processing
    data_t exp_sum = 0;
    for (int d = 0; d < DIGITS; d++) {
    	// Remove the invalid pragma and use standard HLS math operations
    	prediction[d] = hls::expf(dense_out[d] - max_val);  // Use built-in expf implementation

        exp_sum += prediction[d];
    }

    for (int d = 0; d < DIGITS; d++) {
        prediction[d] /= exp_sum;
    }
}

void cnn(data_t img[IMG_ROWS][IMG_COLS], data_t prediction[DIGITS]) {
    // Removed DATAFLOW pragma to enforce sequential execution
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS][1];
    data_t dw_out[IMG_ROWS][IMG_COLS][1];
    data_t pw_out[IMG_ROWS][IMG_COLS][FILTERS];
    data_t pool_out[POOL_ROWS][POOL_COLS][FILTERS];
    data_t flat_out[FLAT_SIZE];

    normalization_and_padding(img, pad_img);
    depthwise_conv(pad_img, dw_out);
    pointwise_conv(dw_out, pw_out);
    max_pooling(pw_out, pool_out);
    flattening(pool_out, flat_out);
    dense_layer_softmax(flat_out, prediction);
}
