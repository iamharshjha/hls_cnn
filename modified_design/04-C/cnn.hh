#ifndef CNN_HH
#define CNN_HH

#include <hls_stream.h>
#include <ap_fixed.h>
#include <stdint.h>
#include <hls_math.h>

// -----------------------------------------------------------------------------
// Network Constants (Matched to the Model)
// -----------------------------------------------------------------------------
#define IMG_ROWS 28
#define IMG_COLS 28
#define IMG_CH 1

#define KRN1_SIZE 5
#define PAD1 2
#define PAD_IMG_ROWS (IMG_ROWS + 2 * PAD1)  // 28 + 4 = 32
#define PAD_IMG_COLS (IMG_COLS + 2 * PAD1)  // 32
#define FILTERS1 3

#define POOL1_SIZE 2
#define POOL1_ROWS (IMG_ROWS / POOL1_SIZE)  // 28/2 = 14
#define POOL1_COLS (IMG_COLS / POOL1_SIZE)  // 14

#define KRN2_SIZE 5
#define CONV2_ROWS (POOL1_ROWS - KRN2_SIZE + 1)  // 14 - 5 + 1 = 10
#define CONV2_COLS (POOL1_COLS - KRN2_SIZE + 1)  // 10
#define FILTERS2 9

#define POOL2_SIZE 2
#define POOL2_ROWS (CONV2_ROWS / POOL2_SIZE)    // 10/2 = 5
#define POOL2_COLS (CONV2_COLS / POOL2_SIZE)    // 5

#define FLAT_SIZE (POOL2_ROWS * POOL2_COLS * FILTERS2) // 5 * 5 * 9 = 225
#define DIGITS 10

// -----------------------------------------------------------------------------
// Data Types
// -----------------------------------------------------------------------------
typedef signed char data_t;
typedef int32_t acc_t;

// -----------------------------------------------------------------------------
// External Weights and Bias Declarations
// -----------------------------------------------------------------------------
extern const data_t conv1_depthwise_weights[KRN1_SIZE][KRN1_SIZE];
extern const data_t conv1_depthwise_bias;
extern const data_t conv1_pointwise_weights[FILTERS1][IMG_CH];
extern const data_t conv1_pointwise_biases[FILTERS1];

extern const data_t conv2_depthwise_weights[KRN2_SIZE][KRN2_SIZE][FILTERS1];
extern const data_t conv2_depthwise_biases[FILTERS1];
extern const data_t conv2_pointwise_weights[FILTERS2][FILTERS1];
extern const data_t conv2_pointwise_biases[FILTERS2];

extern const data_t dense_weights[DIGITS][FLAT_SIZE];
extern const data_t dense_bias[DIGITS];

// -----------------------------------------------------------------------------
// Function Declarations
// -----------------------------------------------------------------------------
data_t relu(data_t x);

void normalization_and_padding(
    data_t img[IMG_ROWS][IMG_COLS],
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS]
);

void depthwise_conv1(
    data_t pad_img[PAD_IMG_ROWS][PAD_IMG_COLS],
    data_t out_feature_map[IMG_ROWS][IMG_COLS]
);

void pointwise_conv1(
    data_t in_feature_map[IMG_ROWS][IMG_COLS],
    data_t out_feature_map[IMG_ROWS][IMG_COLS][FILTERS1]
);

void max_pooling1(
    data_t in_feature_map[IMG_ROWS][IMG_COLS][FILTERS1],
    data_t out_feature_map[POOL1_ROWS][POOL1_COLS][FILTERS1]
);

void depthwise_conv2(
    data_t in_feature_map[POOL1_ROWS][POOL1_COLS][FILTERS1],
    data_t out_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS1]
);

void pointwise_conv2(
    data_t in_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS1],
    data_t out_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS2]
);

void max_pooling2(
    data_t in_feature_map[CONV2_ROWS][CONV2_COLS][FILTERS2],
    data_t out_feature_map[POOL2_ROWS][POOL2_COLS][FILTERS2]
);

void flattening(
    data_t in_feature_map[POOL2_ROWS][POOL2_COLS][FILTERS2],
    data_t flat[FLAT_SIZE]
);

void dense_layer_softmax(
    data_t flat[FLAT_SIZE],
    data_t prediction[DIGITS]
);

void cnn(
    data_t img[IMG_ROWS][IMG_COLS],
    data_t prediction[DIGITS]
);

#endif // CNN_HH

