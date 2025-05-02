#ifndef CNN_HH
#define CNN_HH

#include <ap_fixed.h>

// Network constants
#define IMG_ROWS 28
#define IMG_COLS 28
#define PAD 3
#define PAD_IMG_ROWS (IMG_ROWS + 2*PAD)
#define PAD_IMG_COLS (IMG_COLS + 2*PAD)
#define KRN_ROWS 7
#define KRN_COLS 7
#define FILTERS 4
#define POOL_SIZE 2
#define POOL_ROWS (IMG_ROWS / POOL_SIZE)
#define POOL_COLS (IMG_COLS / POOL_SIZE)
#define FLAT_SIZE (FILTERS * POOL_ROWS * POOL_COLS)
#define DIGITS 10

// Fixed-point type
typedef ap_fixed<16,6> data_t;

// Weights
extern const data_t conv_depthwise_weights[KRN_ROWS][KRN_COLS];
extern const data_t conv_pointwise_weights[FILTERS];
extern const data_t conv_biases[FILTERS];
extern const data_t dense_weights[DIGITS][FLAT_SIZE];
extern const data_t dense_bias[DIGITS];

// Function declarations
data_t relu(data_t x);
void normalization_and_padding(data_t img[IMG_ROWS][IMG_COLS], 
                              data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS][1]);
void depthwise_conv(data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS][1],
                   data_t dw_out[IMG_ROWS][IMG_COLS][1]);
void pointwise_conv(data_t dw_out[IMG_ROWS][IMG_COLS][1],
                   data_t pw_out[IMG_ROWS][IMG_COLS][FILTERS]);
void max_pooling(data_t pw_out[IMG_ROWS][IMG_COLS][FILTERS],
                data_t pool_out[POOL_ROWS][POOL_COLS][FILTERS]);
void flattening(data_t pool_out[POOL_ROWS][POOL_COLS][FILTERS],
               data_t flat_out[FLAT_SIZE]);
void dense_layer_softmax(data_t flat_out[FLAT_SIZE],
                        data_t prediction[DIGITS]);
void cnn(data_t img[IMG_ROWS][IMG_COLS], data_t prediction[DIGITS]);

#endif

