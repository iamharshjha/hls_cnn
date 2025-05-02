#ifndef CONV_WEIGHTS_H
#define CONV_WEIGHTS_H
#include "cnn.hh"

const data_t conv_depthwise_weights[7][7] = {
    {data_t(-0.06566841), data_t(-0.46627125), data_t(-0.30430129), data_t(-0.25582334), data_t(-0.23102243), data_t(-0.20900892), data_t(-0.20200546)},
    {data_t(0.46237344), data_t(0.31418642), data_t(-0.33810270), data_t(-0.09792847), data_t(0.06966354), data_t(-0.15891549), data_t(-0.13529003)},
    {data_t(0.49378383), data_t(0.73360252), data_t(0.10237780), data_t(-0.19439709), data_t(-0.31277052), data_t(0.14840296), data_t(0.35985282)},
    {data_t(-0.29154640), data_t(0.42311341), data_t(0.58530515), data_t(0.38739881), data_t(0.60160416), data_t(0.35677668), data_t(0.28951892)},
    {data_t(-0.14995484), data_t(-0.01090237), data_t(0.12749384), data_t(0.49797392), data_t(0.27396527), data_t(0.16941348), data_t(-0.09527380)},
    {data_t(-0.06515539), data_t(0.22846617), data_t(0.22685173), data_t(-0.11470675), data_t(-0.13309810), data_t(-0.04600252), data_t(-0.16201028)},
    {data_t(0.17889956), data_t(0.05027745), data_t(-0.11644496), data_t(-0.23075472), data_t(-0.06146038), data_t(-0.17205681), data_t(0.00405988)},
};

const data_t conv_pointwise_weights[4] = {
    data_t(0.26507026), data_t(0.64270246), data_t(0.44881517), data_t(-2.25741267)
};

const data_t conv_biases[4] = {
    data_t(-0.03952334), data_t(-1.00083363), data_t(-0.09395918), data_t(0.15807752)
};
#endif
