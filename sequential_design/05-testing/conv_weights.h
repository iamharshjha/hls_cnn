#ifndef CONV_WEIGHTS_H
#define CONV_WEIGHTS_H
#include "cnn.hh"

const data_t conv_depthwise_weights[7][7] = {
    {data_t(-0.15942213), data_t(-0.20580082), data_t(0.17151287), data_t(-0.00057250), data_t(0.08714789), data_t(0.04401876), data_t(0.08346862)},
    {data_t(0.02121362), data_t(0.01203958), data_t(-0.10709566), data_t(-0.52404690), data_t(-0.59024930), data_t(-0.43076447), data_t(-0.49686441)},
    {data_t(-0.18888643), data_t(-0.21724005), data_t(-0.45559007), data_t(-0.40420911), data_t(-0.34961691), data_t(-0.42837611), data_t(-0.26044691)},
    {data_t(-0.31674677), data_t(-0.34747958), data_t(-0.28383267), data_t(0.19938251), data_t(0.04261884), data_t(0.30744830), data_t(-0.25526136)},
    {data_t(0.33402947), data_t(0.16069229), data_t(0.19360547), data_t(-0.15492193), data_t(0.19062747), data_t(0.26891693), data_t(0.27839133)},
    {data_t(0.19655854), data_t(0.34336767), data_t(0.12345763), data_t(0.08530023), data_t(0.06165871), data_t(0.09014075), data_t(0.25715974)},
    {data_t(0.02809121), data_t(-0.00833898), data_t(0.35447961), data_t(-0.09322012), data_t(-0.21154553), data_t(0.00801972), data_t(0.08303965)},
};

const data_t conv_pointwise_weights[4] = {
    data_t(-0.97531062), data_t(-0.65418500), data_t(1.76496184), data_t(0.83284098)
};

const data_t conv_biases[4] = {
    data_t(-0.02249933), data_t(-0.06233141), data_t(0.13405545), data_t(0.17620794)
};
#endif
