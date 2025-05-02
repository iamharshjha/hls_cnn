#ifndef CONV_WEIGHTS_H
#define CONV_WEIGHTS_H
#include <stdint.h>

// Depthwise 1 (5x5)
const int8_t conv1_depthwise_weights[5][5] = {
    {17, 51, 41, 23, -70},
    {0, 127, 24, -42, -72},
    {36, 127, 13, -34, -26},
    {86, 63, 24, 69, 54},
    {19, 26, 21, -1, 42},
};

const int8_t conv1_depthwise_bias = 127;

// Pointwise 1 (3x1)
const int8_t conv1_pointwise_weights[3][1] = {
    {96},
    {-33},
    {127},
};

const int8_t conv1_pointwise_biases[3] = {
    -46, 0, 127
};

// Depthwise 2 (5x5x3)
const int8_t conv2_depthwise_weights[5][5][3] = {
    {
        {12, -5, 10},
        {17, 5, 14},
        {19, -2, 10},
        {6, -23, -1},
        {9, 16, 2},
    },
    {
        {-40, -17, -20},
        {-25, -27, -15},
        {33, -7, 27},
        {70, -18, 54},
        {94, 5, 61},
    },
    {
        {0, 5, -34},
        {-41, 8, 75},
        {-2, 18, 48},
        {127, 6, 2},
        {24, 20, 46},
    },
    {
        {14, -9, 10},
        {-12, 2, 102},
        {71, 2, -7},
        {61, -19, -61},
        {-29, 19, -27},
    },
    {
        {35, -11, 37},
        {20, 29, 18},
        {30, 10, -31},
        {-41, 23, -45},
        {-55, 18, -49},
    },
};

const int8_t conv2_depthwise_biases[3] = {
    2, 0, 127
};

// Pointwise 2 (9x3)
const int8_t conv2_pointwise_weights[9][3] = {
    {-44, -45, 0},
    {11, -14, 16},
    {54, 14, -108},
    {-26, 43, -5},
    {50, -15, -32},
    {-43, 28, -30},
    {-15, -18, -28},
    {-127, -24, 45},
    {15, -27, 27},
};

const int8_t conv2_pointwise_biases[9] = {
    -1, -127, -15, 0, -93, 0, 0, 44, -36
};
#endif
