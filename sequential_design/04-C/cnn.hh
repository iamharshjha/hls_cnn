#ifndef CNN_HH
#define CNN_HH

// =============================================================================
// HLS/FPGA Libraries
// =============================================================================
#include <hls_stream.h>
#include <ap_fixed.h>
#include <hls_math.h>

// =============================================================================
// Network Constants (Matched with Python Training)
// =============================================================================
#define IMG_ROWS 28
#define IMG_COLS 28
#define PAD 3
#define PAD_IMG_ROWS (IMG_ROWS + 2*PAD)  // 34
#define PAD_IMG_COLS (IMG_COLS + 2*PAD)  // 34
#define KRN_ROWS 7
#define KRN_COLS 7
#define FILTERS 4
#define POOL_SIZE 2
#define POOL_ROWS (IMG_ROWS / POOL_SIZE)  // 14
#define POOL_COLS (IMG_COLS / POOL_SIZE)  // 14
#define FLAT_SIZE (FILTERS * POOL_ROWS * POOL_COLS)  // 4*14*14=784
#define DIGITS 10

// =============================================================================
// Fixed-Point Configuration
// =============================================================================
typedef ap_fixed<16,6> data_t;  // 6 integer bits, 10 fractional bits

// =============================================================================
// Weight Declarations (Actual definitions in conv_weights.h/dense_weights.h)
// =============================================================================
extern const data_t conv_depthwise_weights[KRN_ROWS][KRN_COLS];
extern const data_t conv_pointwise_weights[FILTERS];
extern const data_t conv_biases[FILTERS];
extern const data_t dense_weights[DIGITS][FLAT_SIZE];
extern const data_t dense_bias[DIGITS];

// =============================================================================
// Function Declarations
// =============================================================================
data_t relu(data_t x);
void normalization_and_padding(data_t img[IMG_ROWS][IMG_COLS], 
                              data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS]);
void depthwise_conv(data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS], 
                  hls::stream<data_t>& dw_stream);
void pointwise_conv(hls::stream<data_t>& dw_stream, 
                   hls::stream<data_t> pw_stream[FILTERS]);
void max_pooling(hls::stream<data_t> in_stream[FILTERS],
                hls::stream<data_t> pool_stream[FILTERS]);
void flattening(hls::stream<data_t> pool_stream[FILTERS],
               hls::stream<data_t>& flat_stream);
void dense_layer_softmax(hls::stream<data_t>& flat_stream,
                        data_t prediction[DIGITS]);
void cnn(data_t img[IMG_ROWS][IMG_COLS], data_t prediction[DIGITS]);

#endif // CNN_HH


