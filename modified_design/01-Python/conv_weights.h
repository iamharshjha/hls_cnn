#ifndef CONV_WEIGHTS_H
#define CONV_WEIGHTS_H
#include <stdint.h>

// Depthwise 1 (5x5)
const int8_t conv1_depthwise_weights[5][5] = {
    {110, 53, 64, 55, -27},
    {127, 91, 66, 37, 72},
    {61, 118, -71, -8, -9},
    {77, 44, -19, -67, -43},
    {0, 3, -34, -6, -74},
};

const int8_t conv1_depthwise_bias = 127;

// Pointwise 1 (3x1)
const int8_t conv1_pointwise_weights[3][1] = {
    {102},
    {-32},
    {127},
};

const int8_t conv1_pointwise_biases[3] = {
    -2, 0, -127
};

// Depthwise 2 (5x5x3)
const int8_t conv2_depthwise_weights[5][5][3] = {
    {
        {26, 2, 37},
        {9, 37, 22},
        {15, 22, -15},
        {-9, -37, -2},
        {-42, 1, -31},
    },
    {
        {-25, 24, -32},
        {-56, -39, 17},
        {29, -12, 49},
        {66, 16, 37},
        {125, -34, 51},
    },
    {
        {27, -18, -2},
        {78, -6, 6},
        {84, -9, 3},
        {61, 12, -19},
        {66, 4, 127},
    },
    {
        {8, 25, -21},
        {1, 34, -13},
        {-55, 11, -99},
        {-94, -2, -29},
        {-68, -6, 102},
    },
    {
        {-34, -30, -26},
        {-42, -38, -22},
        {-113, -15, -51},
        {-44, 33, 2},
        {4, -27, 60},
    },
};

const int8_t conv2_depthwise_biases[3] = {
    127, 0, 29
};

// Pointwise 2 (9x3)
const int8_t conv2_pointwise_weights[9][3] = {
    {78, 25, -14},
    {-37, -37, 55},
    {76, 13, -127},
    {-123, -25, 42},
    {6, -50, 30},
    {-16, -48, 31},
    {1, -50, 27},
    {26, -39, 20},
    {-41, 31, -52},
};

const int8_t conv2_pointwise_biases[9] = {
    -68, -127, 43, 18, -83, -4, -119, -43, 0
};
#endif
