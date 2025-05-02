#ifndef CONV_WEIGHTS_H
#define CONV_WEIGHTS_H
#include "cnn.hh"

const data_t conv_depthwise_weights[7][7] = {
    {data_t(0.66603398), data_t(0.82231200), data_t(0.38771170), data_t(0.28761169), data_t(0.26623648), data_t(0.14534055), data_t(-0.30000162)},
    {data_t(0.39347607), data_t(0.44383538), data_t(0.58373141), data_t(0.58669239), data_t(0.32578528), data_t(0.14523266), data_t(0.08202577)},
    {data_t(-0.88610911), data_t(-0.11216412), data_t(-0.14687322), data_t(0.19167641), data_t(0.54706371), data_t(0.49206907), data_t(0.43410721)},
    {data_t(-1.11803305), data_t(-0.51026601), data_t(-0.40137666), data_t(-0.45504051), data_t(0.10874413), data_t(0.29050037), data_t(0.52613550)},
    {data_t(-0.24087155), data_t(-0.32878560), data_t(-0.50003725), data_t(-0.43600714), data_t(-0.05035568), data_t(0.59482026), data_t(0.28042680)},
    {data_t(0.15490754), data_t(-0.02844402), data_t(-0.52319407), data_t(-0.04784173), data_t(0.37325913), data_t(0.83830315), data_t(-0.08685090)},
    {data_t(-0.12544586), data_t(-0.68670332), data_t(-0.08156776), data_t(0.24229756), data_t(0.84858447), data_t(0.44997597), data_t(-0.48842430)},
};

const data_t conv_pointwise_weights[4] = {
    data_t(1.05505633), data_t(-0.83740896), data_t(-0.41807765), data_t(-0.24411404)
};

const data_t conv_biases[4] = {
    data_t(0.04008434), data_t(0.00000000), data_t(0.00000000), data_t(0.00000000)
};
#endif
