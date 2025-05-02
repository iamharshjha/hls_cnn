#ifndef CONV_WEIGHTS_H
#define CONV_WEIGHTS_H
#include <stdint.h>

// Depthwise 1 (5x5)
const int8_t conv1_depthwise_weights[5][5] = {
    {71, 112, 116, 43, 91},
    {46, 13, 76, 87, 43},
    {12, -13, -30, 63, 127},
    {-103, -16, -41, 50, 102},
    {-111, -9, 2, 27, 69},
};

const int8_t conv1_depthwise_bias = 127;

// Pointwise 1 (1x3)
const int8_t conv1_pointwise_weights[1][3] = {
    127, 78, -35
};

const int8_t conv1_pointwise_biases[3] = {
    2, -127, 0
};

// Depthwise 2 (5x5x3)
const int8_t conv2_depthwise_weights[5][5][3] = {
    {
        {30, 11, -11},
        {71, -17, 10},
        {27, -44, 9},
        {-33, -40, 13},
        {7, 17, 3},
    },
    {
        {-41, 39, 4},
        {-45, 69, 23},
        {-75, -39, 14},
        {-64, -80, -28},
        {18, 15, -16},
    },
    {
        {-20, -17, 24},
        {-72, 23, 20},
        {-59, 33, 14},
        {-11, -49, 32},
        {13, -68, 21},
    },
    {
        {57, -31, -20},
        {-11, -30, -24},
        {-8, 27, -3},
        {34, 8, 8},
        {50, 33, 20},
    },
    {
        {-3, 58, -5},
        {48, 61, 10},
        {60, 127, -8},
        {89, 95, -3},
        {-1, 36, -11},
    },
};

const int8_t conv2_depthwise_biases[3] = {
    -127, -20, 0
};

// Pointwise 2 (3x9)
const int8_t conv2_pointwise_weights[3][9] = {
    {-65, -7, 65, -9, -107, 9, 127, -5, -34},
    {-54, -8, -2, -31, 79, 78, -126, -52, -59},
    {50, 60, -71, 5, -43, -17, 13, 20, -35},
};

const int8_t conv2_pointwise_biases[9] = {
    0, 0, 1, 0, -2, -127, -20, 0, 0
};
#endif
