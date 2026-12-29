/*
* DEEPCRAFT Studio 5.15.6769.0+d92e997555551ed1a2b08920ea94adfe0b7763cc
* Copyright © 2023- Imagimob AB, All Rights Reserved.
* 
* Generated at 12/13/2026 17:10:21 UTC. Any changes will be lost.
* 
* Model ID  fa0643ad-bb7a-49d4-8cb9-81d1d341c498
* 
* Memory    Size                      Efficiency
* Buffers   17032 bytes (RAM)         100 %
* State     16592 bytes (RAM)         100 %
* Readonly  51932 bytes (Flash)       100 %
* 
* Backend              tensorflow
* Keras Version        2.15.0
* Backend Model Type   Sequential
* Backend Model Name   conv1d-medium-balanced-2
* 
* Class Index | Symbol Label
* 0           | unlabeled
* 1           | background_noise
* 2           | flashlight_on
* 3           | weather
* 4           | sos
* 5           | unknown_speech
* 6           | music
* 7           | scan
* 8           | lock_device
* 9           | take_picture
* 10          | paradox
* 
* Layer                          Shape           Type       Function
* Sliding Window (data points)   [512]           float      dequeue
*    window_shape = [512]
*    stride = 256
*    buffer_multiplier = 1
* Hann smoothing                 [512]           float      dequeue
*    sym = True
* Real Discrete Fourier Transform [257,2]         float      dequeue
*    axis = 0
* Power                          [257,2]         float      dequeue
*    exponent = 2
* Sum                            [257]           float      dequeue
*    axis = 0
* Mel Filterbank                 [26]            float      dequeue
*    num_filters = 26
*    sample_rate = 16000
*    f_low = 300
*    f_high = 8000
*    htk = True
*    librosa = False
* Logarithm                      [26]            float      dequeue
*    base = 0
* Sliding Window (data points)   [125,26]        float      dequeue
*    window_shape = [125,26]
*    stride = 416
*    buffer_multiplier = 1
* Contextual Window (Sliding Window) [125,26]        float      dequeue
*    contextual_length_sec = 2
*    prediction_freq = 4
* Input Layer                    [125,26]        float      dequeue
*    shape = [125,26]
* Convolution 1D                 [63,16]         float      dequeue
*    filters = 16
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 2
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,26,16]
* Batch Normalization            [63,16]         float      dequeue
*    epsilon = 0.001
*    trainable = True
*    scale = True
*    center = True
*    axis = 2
*    gamma = float[16]
*    beta = float[16]
*    mean = float[16]
*    variance = float[16]
* Activation                     [63,16]         float      dequeue
*    activation = relu
*    trainable = True
* Convolution 1D                 [63,32]         float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 1
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,16,32]
* Activation                     [63,32]         float      dequeue
*    activation = relu
*    trainable = True
* Convolution 1D                 [63,32]         float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 1
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,32,32]
* Batch Normalization            [63,32]         float      dequeue
*    epsilon = 0.001
*    trainable = True
*    scale = True
*    center = True
*    axis = 2
*    gamma = float[32]
*    beta = float[32]
*    mean = float[32]
*    variance = float[32]
* Activation                     [63,32]         float      dequeue
*    activation = relu
*    trainable = True
* Max pooling 1D                 [31,32]         float      dequeue
*    pool_size = 2
*    strides = 2
*    padding = valid
*    trainable = True
* Dropout                        [31,32]         float      dequeue
*    rate = 0.05
*    trainable = True
* Convolution 1D                 [31,32]         float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 1
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,32,32]
* Activation                     [31,32]         float      dequeue
*    activation = relu
*    trainable = True
* Convolution 1D                 [31,32]         float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 1
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,32,32]
* Batch Normalization            [31,32]         float      dequeue
*    epsilon = 0.001
*    trainable = True
*    scale = True
*    center = True
*    axis = 2
*    gamma = float[32]
*    beta = float[32]
*    mean = float[32]
*    variance = float[32]
* Activation                     [31,32]         float      dequeue
*    activation = relu
*    trainable = True
* Max pooling 1D                 [15,32]         float      dequeue
*    pool_size = 2
*    strides = 2
*    padding = valid
*    trainable = True
* Dropout                        [15,32]         float      dequeue
*    rate = 0.05
*    trainable = True
* Global average pooling 1D      [32]            float      dequeue
*    trainable = True
* Dense                          [11]            float      dequeue
*    units = 11
*    use_bias = True
*    activation = linear
*    trainable = True
*    weight = float[32,11]
*    bias = float[11]
* Activation                     [11]            float      dequeue
*    activation = softmax
*    trainable = True
* 
* Exported functions:
* 
* int VOICE_dequeue(float *restrict data_out)
*    Description: Dequeue features. RET_SUCCESS (0) on success, RET_NODATA (-1) if no data is available, RET_NOMEM (-2) on internal memory error
*    Parameter data_out is Output of size float[11].
* 
* int VOICE_enqueue(const float *restrict data_in)
*    Description: Enqueue features. Returns SUCCESS (0) on success, else RET_NOMEM (-2) when low on memory.
*    Parameter data_in is Input of size float[1].
* 
* void VOICE_init(void)
*    Description: Initializes buffers to initial state. This function also works as a reset function.
* 
* 
* Disclaimer:
*   The generated code relies on the optimizations done by the C compiler.
*   For example many for-loops of length 1 must be removed by the optimizer.
*   This can only be done if the functions are inlined and simplified.
*   Check disassembly if unsure.
*   tl;dr Compile using gcc with -O3 or -Ofast
*/

/*
* Tensorflow Test Set
* 
* (ACC) Accuracy 57.908 %
* (F1S) F1 Score 61.655 %
* 
* Name of class                                               unlabeled  background_n...    flashlight_on      lock_device            music          paradox             scan              sos     take_picture   unknown_speech          weather
* (TP) True Positive or Correct Positive Prediction                   7               95               66               61               41               56               38               61               68              658               28
* (FN) False Negative or Incorrect Negative Prediction              126               12                7                7               33               10               27                9                9              587               30
* (FP) False Positive or Incorrect Positive Prediction               37              250              226               10                4               69                6                5              225               23                2
* (TN) True Negative or Correct Negative Prediction                1866             1679             1737             1958             1958             1901             1965             1961             1734              768             1976
* (TPR) True Positive Rate or Sensitivity, Recall                5.26 %          88.79 %          90.41 %          89.71 %          55.41 %          84.85 %          58.46 %          87.14 %          88.31 %          52.85 %          48.28 %
* (TNR) True Negative Rate or Specificity, Selectivity          98.06 %          87.04 %          88.49 %          99.49 %          99.80 %          96.50 %          99.70 %          99.75 %          88.51 %          97.09 %          99.90 %
* (PPV) Positive Predictive Value or Precision                  15.91 %          27.54 %          22.60 %          85.92 %          91.11 %          44.80 %          86.36 %          92.42 %          23.21 %          96.62 %          93.33 %
* (NPV) Negative Predictive Value                               93.67 %          99.29 %          99.60 %          99.64 %          98.34 %          99.48 %          98.64 %          99.54 %          99.48 %          56.68 %          98.50 %
* (FNR) False Negative Rate or Miss Rate                        94.74 %          11.21 %           9.59 %          10.29 %          44.59 %          15.15 %          41.54 %          12.86 %          11.69 %          47.15 %          51.72 %
* (FPR) False Positive Rate or Fall-Out                          1.94 %          12.96 %          11.51 %           0.51 %           0.20 %           3.50 %           0.30 %           0.25 %          11.49 %           2.91 %           0.10 %
* (FDR) False Discovery Rate                                    84.09 %          72.46 %          77.40 %          14.08 %           8.89 %          55.20 %          13.64 %           7.58 %          76.79 %           3.38 %           6.67 %
* (FOR) False Omission Rate                                      6.33 %           0.71 %           0.40 %           0.36 %           1.66 %           0.52 %           1.36 %           0.46 %           0.52 %          43.32 %           1.50 %
* (F1S) F1 Score                                                 7.91 %          42.04 %          36.16 %          87.77 %          68.91 %          58.64 %          69.72 %          89.71 %          36.76 %          68.33 %          63.64 %
*/

#include <float.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "voicecommand.h"

// Working memory
static int8_t _buffer[17032];
static int8_t _state[16592];

// Parameters
static const uint32_t _k4[] = {
    0x00000000, 0x381e87c4, 0x391e863b, 0x39b25423, 0x3a1e8019, 0x3a77a0f6, 0x3ab2449b, 0x3af29a52, 
    0x3b1e6790, 0x3b487014, 0x3b776514, 0x3b95a260, 0x3bb2068a, 0x3bd0ddef, 0x3bf2275e, 0x3c0af0c6, 
    0x3c1e058c, 0x3c325144, 0x3c47d325, 0x3c5e8a59, 0x3c767600, 0x3c87ca96, 0x3c94f373, 0x3ca2b513, 
    0x3cb10eef, 0x3cc00079, 0x3ccf891c, 0x3cdfa83e, 0x3cf05d41, 0x3d00d3bf, 0x3d09c324, 0x3d12fc79, 
    0x3d1c7f61, 0x3d264b7e, 0x3d306070, 0x3d3abdd2, 0x3d45633d, 0x3d505049, 0x3d5b8488, 0x3d66ff8d, 
    0x3d72c0e4, 0x3d7ec81a, 0x3d858a5c, 0x3d8bd322, 0x3d923e20, 0x3d98cb17, 0x3d9f79c6, 0x3da649eb, 
    0x3dad3b42, 0x3db44d87, 0x3dbb8073, 0x3dc2d3c0, 0x3dca4724, 0x3dd1da56, 0x3dd98d0a, 0x3de15ef5, 
    0x3de94fc9, 0x3df15f37, 0x3df98cef, 0x3e00ec51, 0x3e0520fd, 0x3e096453, 0x3e0db62a, 0x3e121654, 
    0x3e1684a9, 0x3e1b00fb, 0x3e1f8b1e, 0x3e2422e6, 0x3e28c824, 0x3e2d7aab, 0x3e323a4b, 0x3e3706d7, 
    0x3e3be01f, 0x3e40c5f2, 0x3e45b820, 0x3e4ab678, 0x3e4fc0c8, 0x3e54d6df, 0x3e59f88a, 0x3e5f2596, 
    0x3e645dd0, 0x3e69a105, 0x3e6eeeff, 0x3e74478b, 0x3e79aa74, 0x3e7f1784, 0x3e824743, 0x3e8507a1, 
    0x3e87ccc2, 0x3e8a968a, 0x3e8d64dd, 0x3e9037a0, 0x3e930eb6, 0x3e95ea04, 0x3e98c96d, 0x3e9bacd4, 
    0x3e9e941e, 0x3ea17f2c, 0x3ea46de3, 0x3ea76026, 0x3eaa55d6, 0x3ead4ed8, 0x3eb04b0c, 0x3eb34a56, 
    0x3eb64c99, 0x3eb951b5, 0x3ebc598e, 0x3ebf6406, 0x3ec270fd, 0x3ec58056, 0x3ec891f3, 0x3ecba5b5, 
    0x3ecebb7e, 0x3ed1d32f, 0x3ed4ecaa, 0x3ed807cf, 0x3edb2480, 0x3ede429f, 0x3ee1620c, 0x3ee482a8, 
    0x3ee7a455, 0x3eeac6f2, 0x3eedea63, 0x3ef10e86, 0x3ef4333d, 0x3ef7586a, 0x3efa7dec, 0x3efda3a4, 
    0x3f0064ba, 0x3f01f79e, 0x3f038a6f, 0x3f051d1d, 0x3f06af97, 0x3f0841d0, 0x3f09d3b7, 0x3f0b653c, 
    0x3f0cf651, 0x3f0e86e5, 0x3f1016e9, 0x3f11a64e, 0x3f133504, 0x3f14c2fc, 0x3f165025, 0x3f17dc72, 
    0x3f1967d3, 0x3f1af237, 0x3f1c7b91, 0x3f1e03d0, 0x3f1f8ae6, 0x3f2110c4, 0x3f22955a, 0x3f241899, 
    0x3f259a73, 0x3f271ad8, 0x3f2899b9, 0x3f2a1709, 0x3f2b92b7, 0x3f2d0cb6, 0x3f2e84f6, 0x3f2ffb69, 
    0x3f317001, 0x3f32e2af, 0x3f345365, 0x3f35c214, 0x3f372eaf, 0x3f389927, 0x3f3a016e, 0x3f3b6776, 
    0x3f3ccb32, 0x3f3e2c94, 0x3f3f8b8d, 0x3f40e811, 0x3f424212, 0x3f439982, 0x3f44ee55, 0x3f46407c, 
    0x3f478fec, 0x3f48dc96, 0x3f4a266f, 0x3f4b6d69, 0x3f4cb177, 0x3f4df28e, 0x3f4f30a0, 0x3f506ba2, 
    0x3f51a386, 0x3f52d842, 0x3f5409c9, 0x3f553810, 0x3f56630a, 0x3f578aac, 0x3f58aeeb, 0x3f59cfbb, 
    0x3f5aed11, 0x3f5c06e2, 0x3f5d1d24, 0x3f5e2fcb, 0x3f5f3ecc, 0x3f604a1e, 0x3f6151b6, 0x3f62558a, 
    0x3f63558f, 0x3f6451bc, 0x3f654a07, 0x3f663e67, 0x3f672ed2, 0x3f681b3e, 0x3f6903a2, 0x3f69e7f7, 
    0x3f6ac831, 0x3f6ba44a, 0x3f6c7c39, 0x3f6d4ff4, 0x3f6e1f74, 0x3f6eeab2, 0x3f6fb1a4, 0x3f707443, 
    0x3f713289, 0x3f71ec6c, 0x3f72a1e7, 0x3f7352f3, 0x3f73ff87, 0x3f74a79e, 0x3f754b32, 0x3f75ea3b, 
    0x3f7684b4, 0x3f771a97, 0x3f77abdd, 0x3f783882, 0x3f78c080, 0x3f7943d1, 0x3f79c270, 0x3f7a3c5a, 
    0x3f7ab188, 0x3f7b21f6, 0x3f7b8da1, 0x3f7bf483, 0x3f7c5699, 0x3f7cb3df, 0x3f7d0c52, 0x3f7d5fee, 
    0x3f7daeaf, 0x3f7df893, 0x3f7e3d97, 0x3f7e7db8, 0x3f7eb8f4, 0x3f7eef48, 0x3f7f20b3, 0x3f7f4d32, 
    0x3f7f74c3, 0x3f7f9766, 0x3f7fb519, 0x3f7fcdda, 0x3f7fe1a9, 0x3f7ff085, 0x3f7ffa6d, 0x3f7fff61, 
    0x3f7fff61, 0x3f7ffa6d, 0x3f7ff085, 0x3f7fe1a9, 0x3f7fcdda, 0x3f7fb519, 0x3f7f9766, 0x3f7f74c3, 
    0x3f7f4d32, 0x3f7f20b3, 0x3f7eef48, 0x3f7eb8f4, 0x3f7e7db8, 0x3f7e3d97, 0x3f7df893, 0x3f7daeaf, 
    0x3f7d5fee, 0x3f7d0c52, 0x3f7cb3df, 0x3f7c5699, 0x3f7bf483, 0x3f7b8da1, 0x3f7b21f6, 0x3f7ab188, 
    0x3f7a3c5a, 0x3f79c270, 0x3f7943d1, 0x3f78c080, 0x3f783882, 0x3f77abdd, 0x3f771a97, 0x3f7684b4, 
    0x3f75ea3b, 0x3f754b32, 0x3f74a79e, 0x3f73ff87, 0x3f7352f3, 0x3f72a1e7, 0x3f71ec6c, 0x3f713289, 
    0x3f707443, 0x3f6fb1a4, 0x3f6eeab2, 0x3f6e1f74, 0x3f6d4ff4, 0x3f6c7c39, 0x3f6ba44a, 0x3f6ac831, 
    0x3f69e7f7, 0x3f6903a2, 0x3f681b3e, 0x3f672ed2, 0x3f663e67, 0x3f654a07, 0x3f6451bc, 0x3f63558f, 
    0x3f62558a, 0x3f6151b6, 0x3f604a1e, 0x3f5f3ecc, 0x3f5e2fcb, 0x3f5d1d24, 0x3f5c06e2, 0x3f5aed11, 
    0x3f59cfbb, 0x3f58aeeb, 0x3f578aac, 0x3f56630a, 0x3f553810, 0x3f5409c9, 0x3f52d842, 0x3f51a386, 
    0x3f506ba2, 0x3f4f30a0, 0x3f4df28e, 0x3f4cb177, 0x3f4b6d69, 0x3f4a266f, 0x3f48dc96, 0x3f478fec, 
    0x3f46407c, 0x3f44ee55, 0x3f439982, 0x3f424212, 0x3f40e811, 0x3f3f8b8d, 0x3f3e2c94, 0x3f3ccb32, 
    0x3f3b6776, 0x3f3a016e, 0x3f389927, 0x3f372eaf, 0x3f35c214, 0x3f345365, 0x3f32e2af, 0x3f317001, 
    0x3f2ffb69, 0x3f2e84f6, 0x3f2d0cb6, 0x3f2b92b7, 0x3f2a1709, 0x3f2899b9, 0x3f271ad8, 0x3f259a73, 
    0x3f241899, 0x3f22955a, 0x3f2110c4, 0x3f1f8ae6, 0x3f1e03d0, 0x3f1c7b91, 0x3f1af237, 0x3f1967d3, 
    0x3f17dc72, 0x3f165025, 0x3f14c2fc, 0x3f133504, 0x3f11a64e, 0x3f1016e9, 0x3f0e86e5, 0x3f0cf651, 
    0x3f0b653c, 0x3f09d3b7, 0x3f0841d0, 0x3f06af97, 0x3f051d1d, 0x3f038a6f, 0x3f01f79e, 0x3f0064ba, 
    0x3efda3a4, 0x3efa7dec, 0x3ef7586a, 0x3ef4333d, 0x3ef10e86, 0x3eedea63, 0x3eeac6f2, 0x3ee7a455, 
    0x3ee482a8, 0x3ee1620c, 0x3ede429f, 0x3edb2480, 0x3ed807cf, 0x3ed4ecaa, 0x3ed1d32f, 0x3ecebb7e, 
    0x3ecba5b5, 0x3ec891f3, 0x3ec58056, 0x3ec270fd, 0x3ebf6406, 0x3ebc598e, 0x3eb951b5, 0x3eb64c99, 
    0x3eb34a56, 0x3eb04b0c, 0x3ead4ed8, 0x3eaa55d6, 0x3ea76026, 0x3ea46de3, 0x3ea17f2c, 0x3e9e941e, 
    0x3e9bacd4, 0x3e98c96d, 0x3e95ea04, 0x3e930eb6, 0x3e9037a0, 0x3e8d64dd, 0x3e8a968a, 0x3e87ccc2, 
    0x3e8507a1, 0x3e824743, 0x3e7f1784, 0x3e79aa74, 0x3e74478b, 0x3e6eeeff, 0x3e69a105, 0x3e645dd0, 
    0x3e5f2596, 0x3e59f88a, 0x3e54d6df, 0x3e4fc0c8, 0x3e4ab678, 0x3e45b820, 0x3e40c5f2, 0x3e3be01f, 
    0x3e3706d7, 0x3e323a4b, 0x3e2d7aab, 0x3e28c824, 0x3e2422e6, 0x3e1f8b1e, 0x3e1b00fb, 0x3e1684a9, 
    0x3e121654, 0x3e0db62a, 0x3e096453, 0x3e0520fd, 0x3e00ec51, 0x3df98cef, 0x3df15f37, 0x3de94fc9, 
    0x3de15ef5, 0x3dd98d0a, 0x3dd1da56, 0x3dca4724, 0x3dc2d3c0, 0x3dbb8073, 0x3db44d87, 0x3dad3b42, 
    0x3da649eb, 0x3d9f79c6, 0x3d98cb17, 0x3d923e20, 0x3d8bd322, 0x3d858a5c, 0x3d7ec81a, 0x3d72c0e4, 
    0x3d66ff8d, 0x3d5b8488, 0x3d505049, 0x3d45633d, 0x3d3abdd2, 0x3d306070, 0x3d264b7e, 0x3d1c7f61, 
    0x3d12fc79, 0x3d09c324, 0x3d00d3bf, 0x3cf05d41, 0x3cdfa83e, 0x3ccf891c, 0x3cc00079, 0x3cb10eef, 
    0x3ca2b513, 0x3c94f373, 0x3c87ca96, 0x3c767600, 0x3c5e8a59, 0x3c47d325, 0x3c325144, 0x3c1e058c, 
    0x3c0af0c6, 0x3bf2275e, 0x3bd0ddef, 0x3bb2068a, 0x3b95a260, 0x3b776514, 0x3b487014, 0x3b1e6790, 
    0x3af29a52, 0x3ab2449b, 0x3a77a0f6, 0x3a1e8019, 0x39b25423, 0x391e863b, 0x381e87c4, 0x00000000
};

static const uint32_t _k12[] = {
    0x00000009, 0x0000000c, 0x0000000f, 0x00000012, 0x00000015, 0x00000019, 0x0000001d, 0x00000021, 
    0x00000026, 0x0000002b, 0x00000031, 0x00000036, 0x0000003d, 0x00000044, 0x0000004b, 0x00000054, 
    0x0000005d, 0x00000066, 0x00000071, 0x0000007c, 0x00000088, 0x00000096, 0x000000a4, 0x000000b4, 
    0x000000c4, 0x000000d7, 0x000000eb, 0x00000100
};

static const uint32_t _k18[] = {
    0xbcb7c3e2, 0x3c9eb118, 0x3d74f206, 0x3caf5fc2, 0xbd047d77, 0xbd01d8b9, 0x3ba2dc82, 0x3cdf0a9a, 
    0xbb8898c9, 0x3bfda3c9, 0xbcd8c4fb, 0xbce765a1, 0x3c229c7d, 0xbc3dfe52, 0xbd5437af, 0x3b851f28, 
    0xbbcf418f, 0x3baf18eb, 0x3d092861, 0x3c0e0772, 0xbb6a4ac6, 0x3c9c01e1, 0x3d0ed417, 0x3d0bbf1c, 
    0x3d008584, 0x3cae9369, 0x3ce0c69a, 0x3d8bda31, 0x3dae5fab, 0x3db1f7a6, 0x3b8b1b0c, 0xbcb3d889, 
    0x3b575587, 0x3c398437, 0x3d4dd715, 0x3d591a49, 0xbccc4b23, 0xbd2cde12, 0xbd40602a, 0xbb1c451b, 
    0xbd3466f5, 0xbc95fcef, 0xbd02bbcd, 0xbcf928bc, 0xbb14ee21, 0xbd14757d, 0xbd25ceb5, 0xbd208356, 
    0xbc774f40, 0xbc441622, 0x3c1f887a, 0xbc855908, 0x3cdacf0c, 0x3d6d3fe3, 0x3d9e7ed7, 0x3dc404d2, 
    0x3cfcb122, 0xbbb04bde, 0x3d282816, 0x3d12f172, 0x3c629b62, 0x3d4ce190, 0x3b38aaf8, 0xbd2f13dc, 
    0xbc6a5bc7, 0x3b527dec, 0xbd446801, 0x3c42abca, 0x3c2ee8e2, 0xbcb544c3, 0x3c13c023, 0x3c410966, 
    0x3b721a60, 0xbc483b9b, 0xbb784754, 0x3d4e16f6, 0x3d0406fa, 0x3b9dc7de, 0x3dfb8311, 0x3df8eb18, 
    0xbc958cbb, 0xbc80dfd6, 0xbd10971e, 0xbbbc69be, 0xbdee4d98, 0xbcb78cec, 0x3d0d6de9, 0x3d9f5431, 
    0x3dba2655, 0x3e05316f, 0x3e04b283, 0xbc8424bd, 0xbdcb8f63, 0x3cc2b9c2, 0x3cefee20, 0xbbad7bb7, 
    0xbd8b3882, 0xbd420199, 0x3d18f550, 0x36941a03, 0xbcccf19a, 0xbc460a29, 0xbd2588e8, 0x3c848f7d, 
    0xbd42a7fb, 0x397df16a, 0xbdadcaa4, 0xbcfd704b, 0xbbb5b5b1, 0x3d45e66f, 0x3c3fe085, 0xbe015778, 
    0x3cad2b8a, 0x3dc730a5, 0x3dcca21a, 0x3e222c3b, 0x3e3a1a7d, 0x3db9bb10, 0xbd6b646a, 0xbd9f1b28, 
    0x3c4e2ba0, 0x3c30885a, 0xbd62d65b, 0xb9c18c3f, 0x3c94f04d, 0x3d4ee0a0, 0xbbacd4bc, 0x3b5a4df3, 
    0x3ca40817, 0x3cf5836d, 0xbcef4297, 0xbd93d64c, 0xbe04810b, 0xbe166a4b, 0xbd5ac355, 0xbcaf3cc2, 
    0xbc676b9b, 0xbd808c74, 0x3caebf94, 0x3c9f8dbd, 0xbd657b2c, 0x3d83e6f5, 0x3dfc4b0f, 0xbcff964f, 
    0xbdd2f0ba, 0xbc4a6467, 0x3c8f350a, 0xbb82bdd2, 0xbc688fd1, 0xbd47fccd, 0xbce8f4e1, 0x3d1178db, 
    0xbda80709, 0xbd7743cd, 0xbda25751, 0xbcee2d03, 0x3ddf0963, 0xbc34d68e, 0xbc412980, 0xbdaf92c9, 
    0x3e11a99f, 0x3dd85e12, 0x3d8b0165, 0x3b04fd80, 0x3cc3cfcd, 0x3d09d430, 0xbdbea460, 0x3cfe992b, 
    0x3d8811fc, 0xbdaafb41, 0xbd8af60a, 0x3e21b9d7, 0xbd1c93e5, 0xbe0c35b8, 0x3d84059d, 0x3bfa8c5b, 
    0x3d216a33, 0x3dce45d6, 0xbd9c2f9a, 0x3c9b3e96, 0x3c078e70, 0x3a3dd956, 0x3e8afd18, 0x3cf01af0, 
    0xbde09f2d, 0xbdfed99a, 0x3d71deb8, 0x3e43952c, 0x3e4bdd83, 0xbeac407c, 0xbdcb31b3, 0xbd4b298f, 
    0xbda6a5a2, 0x3c326041, 0xbd81bffd, 0xbda4035e, 0xbe1dc47b, 0x3dc90414, 0x3dc4c718, 0xbde2c4f5, 
    0x3e3076c7, 0x3d7b0ec4, 0x3c60f2ca, 0xbb8434b2, 0xbc97e05c, 0x3cd713d4, 0x3cfa9b40, 0x3daed433, 
    0x3d48ba82, 0xbd814503, 0xbe2e2dcd, 0xbddf66e8, 0x3d2b3298, 0x3d5b4ece, 0x3d9736f9, 0xbe6c9f39, 
    0x3df4dd15, 0x3d8ec593, 0xbd01807d, 0x3db501a5, 0x3c9accf7, 0xbe0b856a, 0xbc6f102d, 0x3e017687, 
    0xbdb71ea6, 0xbddef249, 0x3da3d417, 0x3d8973ee, 0xbbe6b4a5, 0x3c937f3d, 0xbc82d5ed, 0xbd32b2a0, 
    0xbd16716a, 0x3cc55830, 0xbdc1f768, 0x3ca90004, 0x3ba668f1, 0x3dcd57df, 0x3e01f130, 0x3e3dd305, 
    0x3e55367d, 0x3b02e707, 0xbd5d7ce3, 0xbd9b8d5a, 0x3dcea388, 0x3d8c60b6, 0x3ccf184b, 0x3d3f2df5, 
    0xbd6e12da, 0xbe3b186e, 0xbe1aaddd, 0xbd8082c6, 0xbd7a6c20, 0xbdaedabc, 0xbdc961fd, 0xbd86c73b, 
    0xbe23cc6e, 0xbe0ec88d, 0xbdc03acc, 0x3caa1644, 0xbe0d4481, 0xbdb44480, 0x3d855966, 0xbd2b20d0, 
    0xbe31eb81, 0x3d2c9bcf, 0x3cda7cbb, 0xbe1da6d3, 0xbdbceb78, 0xbe3854ed, 0x3e157f61, 0x3e402554, 
    0x3e09d870, 0x3cc136d8, 0xbd8bbfa3, 0xbd903e43, 0x3c8f3e08, 0x3d5c1068, 0x3d1f0ab7, 0x3c4416ee, 
    0x3b8e7222, 0x3e3796f7, 0xbd0cbd25, 0xbc889c30, 0x3dca2ce6, 0x3d14ef3a, 0xbc86d9e4, 0xbcd3f92e, 
    0xbcba9a1c, 0xbe4db02a, 0x3d0b5b72, 0x3e48f710, 0x3e194e6e, 0xbe274fc2, 0xbd6df240, 0xbd4cccd7, 
    0x3c042fcb, 0x3df6cde7, 0x3d12af24, 0x3d7e1ab2, 0xbc937c33, 0xbdaf5724, 0x3cfc35db, 0x3d7a2036, 
    0x3c904831, 0xbd963beb, 0x3babd641, 0x3de312f3, 0x3ca04e8d, 0x3d9faaaa, 0x3dda02ea, 0x3df0e27b, 
    0xba156e21, 0xbd8a21ca, 0xbd45f3eb, 0xbd802f84, 0xbd8f2ee4, 0x3cf08ddc, 0xbc2fc04b, 0xbd720b71, 
    0xbd56c2d3, 0xb9a66648, 0x3ccd3894, 0x3c337a6b, 0x3d0b51d1, 0x3d191579, 0x3dcea834, 0x3dd461dc, 
    0xb9f12ad5, 0xbd32a785, 0xbb95a6dd, 0xbd22e654, 0x3c2a1e22, 0xbd4ea57d, 0xbd4432e1, 0xba236864, 
    0x3c06698b, 0xbcde8dbb, 0xbc1bee35, 0x3c388672, 0x3d392f4e, 0xbb78de9a, 0x3c526291, 0x3c84c168, 
    0x3c8d6471, 0xbc91267a, 0x3bb5c094, 0x3c829b1f, 0x3cff5667, 0x3bd96932, 0x3d910138, 0x3de27cae, 
    0x3e2e483e, 0x3d9845b6, 0x3ce8e829, 0xbc9d1163, 0xbbc460e6, 0xbd3ab717, 0xbbd4b6cd, 0xbce17543, 
    0xbd6efe2c, 0x3c705aa2, 0x3ca70173, 0xbcc68bae, 0xbc8ef2ea, 0xbcdbc6b2, 0x3d15d662, 0x3cdd482b, 
    0x3d4d17ce, 0x3d22e256, 0xb96eca48, 0x3c17210b, 0x3cdc626c, 0xbcc775df, 0x3c1ca171, 0x3c0db76c, 
    0x3d020838, 0x3cb1d63c, 0x3dabb4a4, 0x3d5df011, 0xbcfdcba3, 0xbdb72348, 0xbc53ea19, 0xbd644e68, 
    0x39fcf9b1, 0xbd89b54e, 0x3bfb58e7, 0x3beff8ca, 0x3d5db179, 0xbcc7e275, 0x3d9b7b19, 0x3ce29873, 
    0x3dc3665d, 0x3d698abb, 0x3b7baac1, 0xbcb5c4b7, 0x3cc60725, 0x3d9268c0, 0xbc0b4c7e, 0xbe04084a, 
    0xbd1f5f79, 0x3baa72e1, 0x3c343d5a, 0x3db7df4f, 0x3e182e47, 0x3a4081b3, 0x3d3e74f7, 0x3db81271, 
    0x3dbb9599, 0x3d3ed5d5, 0x3cf0a2f9, 0xbd2bf158, 0xbd3d6b3f, 0x3d347cac, 0x3d42d5c3, 0xbc8b8601, 
    0x3ce65df9, 0x3d416517, 0x3d1a0fae, 0x3d9d2927, 0xbc9041ab, 0xbda532e0, 0x3c317acb, 0x3d5f2253, 
    0x3c0ff091, 0xbde25992, 0xbde373dd, 0xbdb552db, 0xbd11e8a2, 0x3ddef05a, 0x3e20b220, 0xbd7abde9, 
    0x3a318b65, 0x3db7467c, 0x3ad3064a, 0x3cf00c5d, 0xbc0455fd, 0xbd0b3b04, 0xbd01a11f, 0x3d0bab0f, 
    0x3d554030, 0xbc907a4d, 0xbc94f390, 0xbd054d32, 0xbc80698b, 0xbc39c965, 0x3c0805ae, 0xbda9c198, 
    0xbab33e38, 0x3d803c38, 0xbb34aae8, 0xbdd8f1b2, 0xbd3ff7fd, 0xbcb115e8, 0xbc8224f0, 0x3d495997, 
    0x3d50d2b3, 0xbd1457b2, 0xbaed21c3, 0x3d8c48b3, 0x3b6495ae, 0xbc921fba, 0x3a6b54a7, 0xbd29d6bf, 
    0xbd5db3d5, 0x3d4fe53e, 0x3cdee290, 0xbce83cd2, 0x3d07d55c, 0x3d6582d1, 0x3c70fd9b, 0xbd265566, 
    0xbdfd81f4, 0x3dbc117f, 0xbd53f355, 0xbdb8e42e, 0x3d8df6f9, 0x3c4bdb22, 0xbda296da, 0x3afe806e, 
    0xbc5332e7, 0xbb3d9861, 0x3d5436ab, 0xbcd5f6e1, 0x3cf21a34, 0x3c90bcb7, 0xbd904a93, 0xbc884622, 
    0xbcb08c2f, 0x3cc8bbfe, 0xbbdca9da, 0x3d443514, 0x3c75c550, 0xbd03e03e, 0x3dbc85ba, 0x3df8c789, 
    0x3bb786de, 0x3cb5b9f5, 0xbc885567, 0x3d0a1128, 0x3a2ad193, 0xbdd7d1fe, 0xbd61afd5, 0xbcecbacb, 
    0xbe36a149, 0xbdce46da, 0xbd6523a8, 0xbd2cc089, 0xbc052995, 0xbd43b5b4, 0x3da9adc1, 0x3da590c2, 
    0xbd8bd67c, 0xbd24c758, 0xbc29ee9a, 0xbce4d0a4, 0xbc3844df, 0x3d7bddb9, 0xbc698b44, 0xbc92aa82, 
    0x3c952859, 0x3cea1739, 0xbcb2c167, 0xbcbeec93, 0xbd0f5c9e, 0x3d2ad4e1, 0xbdbe77ce, 0xbcc54e65, 
    0x3d582b61, 0xbb86b958, 0xbd1f5661, 0xbc32ec1a, 0xbd3ce8e2, 0xbd04e759, 0x3b2fdc99, 0xbce6ad91, 
    0x3d83fabe, 0x3dae8375, 0xbd49f9a5, 0xbd235c6c, 0xbd57a6b1, 0xbc07ad99, 0xbc12ce37, 0x3d74b536, 
    0x3b690654, 0xbd4bbeab, 0xbb0e3ce0, 0x3d04527c, 0x3e1325f1, 0x3d14072a, 0x3d5af9cc, 0x3d92cded, 
    0xbe4001d1, 0xbdab78a9, 0x3ded40fd, 0x3ca28176, 0x3c5dc0b8, 0xbdc31573, 0xbac4dc0d, 0xbc05c650, 
    0x3dcfb946, 0xbdae5e40, 0xbdaee3e5, 0xbcc2e2ce, 0x3ce88a18, 0x3d73c9dd, 0xbcad53b4, 0x3d60b68b, 
    0xbc60143a, 0xbd819b10, 0xbd934626, 0xbbb38ae4, 0x3d7ffee6, 0xbc7cbf8f, 0x3b88189f, 0xbcef416c, 
    0xbcb01074, 0xbe0408ac, 0xbef6958c, 0xbd750e32, 0x3da2b0d0, 0x3ca936d1, 0x3c657f6a, 0xbd8fc6f4, 
    0xbca92fee, 0xbcc2470d, 0x3d4757ca, 0x3d46c36d, 0xbd36b80a, 0x3c242845, 0x3d35a208, 0x3daed1b8, 
    0xbd12e00a, 0x3c5d22fa, 0x3d1b9648, 0xbbf0f655, 0xbd5e8e17, 0x3d0b0bb6, 0xbd9f3d99, 0x3cc7fbd8, 
    0x3d0e4c90, 0xbdc5152d, 0xbccb1bff, 0xbd47d9dc, 0xbe0400aa, 0xbe01720c, 0xbc7c227f, 0xbca80c1b, 
    0x3dce9e4b, 0xbbca5369, 0xbc7cd4bb, 0x3a479fbf, 0x3e153c41, 0x3c7e3e2f, 0x3d6a3b8f, 0x3cec0e61, 
    0x3ce6fc55, 0x3da16883, 0x3d0198ca, 0x3d7fac51, 0x3cbc162c, 0xbd2df822, 0xbb97866d, 0x3cc126c8, 
    0x3d68f293, 0x3c174be4, 0x3d247230, 0xbd0a3c6e, 0xbe03b45b, 0xbdb83835, 0x3cdefbf9, 0x3d9cc9f3, 
    0x3e1264bb, 0x3b826707, 0xbceba6df, 0xbd08a8ce, 0xbcc0ac8d, 0xbd80fd8b, 0x39a10673, 0xbdb8d9f7, 
    0xb98b4372, 0xbd2235ee, 0xbd723c08, 0xbac9fbaf, 0x3da84b26, 0x3d93c668, 0xbbde650d, 0xbc8ae77b, 
    0x3b4ee8c7, 0xbd9ba497, 0x3de917df, 0x3d99b726, 0x3b04da66, 0x3cb53bb0, 0xbd63935f, 0x3d4e7f70, 
    0x3e4cc1ca, 0x3e1e51d8, 0x3c7ff91c, 0xbd54631a, 0xbdf8b23f, 0xbddfc6d4, 0xbdf0e57f, 0xbd1685d4, 
    0x3ce5547e, 0xbd353bd6, 0x3d9b486a, 0x3c94fd96, 0xbda1ac1d, 0xbd10855a, 0x3d70e408, 0xba801bc3, 
    0x3c862fab, 0x3d29e6b5, 0xbc824bab, 0xbd197ae9, 0x3db70cc5, 0x393db986, 0x3c411cc6, 0x3d2a9c05, 
    0xbdae14aa, 0xbd93fc3c, 0x3db7feb2, 0x3e39bad3, 0xbcd12620, 0xbdadbe8c, 0xbd87ddd0, 0x3d563acc, 
    0xbc81f2e9, 0xbd3d8dda, 0xbd6ed396, 0x3a0cf7a0, 0x3d6761dc, 0xbb642a82, 0xbd128271, 0xbcee27d6, 
    0x3d47cf62, 0xbd2018d0, 0xbd6a350d, 0x3d214d14, 0x3c5a64c2, 0x3ba0ff31, 0x3d498df6, 0xbd8cf4c8, 
    0xbc976544, 0x3cfa9860, 0x3d79699b, 0xbb029679, 0x3d655558, 0x3cd29007, 0xbdaa7e61, 0xbd2b9c5a, 
    0xbd0bcd01, 0xbd077d37, 0x3cb07792, 0x3da4a111, 0x3cb6dc11, 0xb812f18d, 0xbcbb6773, 0xbcce78f5, 
    0xbb9498e4, 0x3b915b62, 0x3d3b5123, 0x3c87c138, 0x3cc4756a, 0x3d0ab966, 0x3cb8cfe4, 0x3b11e658, 
    0xbcdde533, 0x3be2c48c, 0x3c5e0a8c, 0x3ceba68d, 0x3dca01ba, 0x3c90f4f2, 0x3db12f81, 0x3e00f9f5, 
    0xb99b6b4c, 0xbcfbb185, 0xbd6ef0e1, 0xbc608b7e, 0xbd1e29d9, 0x3da02d3a, 0xbce34696, 0xbd29f125, 
    0xbd82dc2c, 0xbdcaf382, 0x3c58ac46, 0x3cc74dc5, 0x3bf03135, 0x3b589041, 0x3d075ae2, 0x3d06316d, 
    0x3ce37a50, 0x3bd87135, 0xbd0e7113, 0xbdb57d9e, 0xbe1ee5a0, 0xbd2489c4, 0xbccfd42c, 0xbd9591e7, 
    0x3b87e713, 0x3d701f71, 0xbd63c7fe, 0xbd3a2869, 0xbd2fa9fa, 0xbd2bfcc3, 0x3cae6073, 0x3dbe3f22, 
    0x3a003ea7, 0xbcb9a57b, 0xbd4541ee, 0xbdb9615b, 0xbcdccd99, 0xbc46ac83, 0x3ca55262, 0xbbbb9e8e, 
    0x3ba2b424, 0x3bd8b3c0, 0x39609bb7, 0xbc97843e, 0x3e7520eb, 0x3d3e90c1, 0xbd02d47e, 0x3d0588b1, 
    0x3d98bf31, 0xbcb5a0ba, 0xbd4292de, 0x3c027194, 0x3d2b7c74, 0x3cb082ac, 0xbca431b6, 0xbd3d6776, 
    0xbc175f8b, 0x3d1d3422, 0x3de4e8f6, 0x3d0421fc, 0xbc9d1de7, 0x3bb84ac0, 0xbb11594c, 0xbd3529ec, 
    0xbd2ba2db, 0xbd8ea84e, 0xbcae4560, 0xbca4a25a, 0x3b95df0d, 0xbb1840be, 0x3e65c82c, 0x3cb43ca3, 
    0xbd3a604a, 0xbce7cba2, 0x3d0d37f5, 0xbcc5a777, 0xbc4cd281, 0xbcaca58f, 0xbcdda84a, 0xbc648e24, 
    0xbd2a9a86, 0xbd684aa3, 0x3c294c66, 0x3dbb0939, 0x3cb61786, 0xbd3abb7a, 0xbd4b3d44, 0xb941ed34, 
    0x3c6ec8ca, 0xba913cfc, 0xbb2e4172, 0xbc9eef98, 0xbd68d603, 0xbd2a4f53, 0x3bd18c28, 0xbcbd160a, 
    0x3e45c8dd, 0x3cb2647a, 0xbd92b58f, 0x3b81a2d2, 0x3d1a02f7, 0xbd3d7df4, 0xbd27defd, 0xba8e7fb7, 
    0xbbfb6fff, 0xbcd7c46c, 0xbc373e61, 0xbcc56edc, 0x3cc506ea, 0x3d5e2f9f, 0x3ca4cff2, 0xbcd1e5b0, 
    0xbd307518, 0xba3b6f78, 0x3cb5fd99, 0xbbb16165, 0x3d6123a8, 0xbc46cff3, 0x3c7bb3c0, 0xbd119453, 
    0x3d0b52f2, 0x3d06ebfb, 0xbb5be393, 0xbc45aee4, 0xbcd724a0, 0x3c68dc9f, 0x3d67652a, 0x3d0f5b31, 
    0xbc4bb51a, 0x3d3ba131, 0x3a9c9e74, 0xbaebdc63, 0x3cf066a9, 0x3b97cfe4, 0x3cc15b5b, 0xbc9d37bc, 
    0xbc5fd63c, 0x3cd82e8d, 0x3c39ae8f, 0x3c39b776, 0x3c5d5f15, 0x3d03a4b0, 0x3cd2f432, 0xbd0b60bd, 
    0xbd285e51, 0x3ab7d5c3, 0x3b9bcdfa, 0xbd7d1e26, 0xbd7f0f1a, 0xbd63a24c, 0xbc1cc91a, 0xbac521bc, 
    0xbac563ff, 0x3c53801d, 0xbd361737, 0x3cc1a443, 0x3b688c74, 0x3d62d329, 0x3d5b0781, 0x3cb32c28, 
    0x3c380b01, 0x3c08c47b, 0xbc36e411, 0xba9d199c, 0xbcc28d4e, 0xbc6c4459, 0xbd026aee, 0xbbdc4c81, 
    0x3c38170b, 0xbd4de710, 0xbd7b9df0, 0xbc19138f, 0xbb6eaa1c, 0xbd99ed67, 0xbcd34117, 0x3c1348ed, 
    0xbcc2e63f, 0x3b898585, 0x3c8b3eb5, 0xbc6b41e3, 0xbd4037fb, 0x3d69e927, 0xbc8fe370, 0xbb0a455a, 
    0x3d32567a, 0x3d0ce848, 0xbaf4ef6a, 0xbc97a6c6, 0xbd267871, 0xbc218dec, 0x3caa9b5b, 0x3bcbb707, 
    0x3b92b764, 0x3d02ca9b, 0x3bd03758, 0xbd9195ed, 0xbd86105d, 0x3ba1340e, 0xbc0273e5, 0xbdc0e481, 
    0xbd450d6c, 0x3bca7ed9, 0xbcfa459e, 0xbd552f08, 0xbd3b0eba, 0xbc335c36, 0x3d3140db, 0x3d06539a, 
    0x3d32e719, 0x3d0661d4, 0x3d3a79b4, 0x3b1bff7e, 0xbd85b09d, 0xbc1b4cdf, 0x3d1d098f, 0xbd1ebdbb, 
    0xbdd75547, 0x3cd5259e, 0x3d11f538, 0xbd5cdc74, 0x3d2d36db, 0x3cc3349b, 0xbb30fe38, 0x3cc43ae6, 
    0x3cf07d68, 0xbdc90e1f, 0xbd5b3b8c, 0x3cf64b3a, 0x3bc8f9b2, 0xbc059cfd, 0xbc9ec39a, 0x3d0ebdc0, 
    0x3d177897, 0x3d759fc2, 0x3cdc8037, 0x3de7040e, 0x3dc97a99, 0x3d254c40, 0xbcca3148, 0xbd163902, 
    0xbb8f216e, 0xbc119b3a, 0xbd59bf92, 0x3d15bc50, 0x3d9e1255, 0xbd711c05, 0x3d87cb4c, 0x3d751445, 
    0x3d8d3861, 0x3dcea8e9, 0x3d6493ee, 0xbaf60354, 0xbdc3a38f, 0xbc0a8934, 0xbbadfc9d, 0x3abc1607, 
    0x3a398d1a, 0xbd1963b0, 0xbd28e47f, 0x3c11b1ac, 0x3cd0d39d, 0x3d18a3b0, 0x3da9683d, 0x3d4a8ba2, 
    0xbd8882c7, 0xbd4fad0c, 0xbccd7221, 0xbd201b9f, 0xbd87aa39, 0x3cc0748a, 0x3d306cc8, 0xbd3c2b3e, 
    0x3d93b783, 0x3d4f7853, 0x3d1f70d2, 0x3dae8f92, 0x3d1aff47, 0xbcea5733, 0xbc613f0c, 0x3bc5e6e1, 
    0x3d5c70c5, 0x3bb8a8b1, 0xbd63c330, 0x3c381d75, 0x3ddb60ed, 0xbc047212, 0x3c66593d, 0x3ccde522, 
    0xbbe0ccd4, 0xbc51ec01, 0x3c5967a3, 0x3d8783ce, 0xbd042839, 0x3da1797a, 0x3d9cc5f3, 0x3da01f83, 
    0x3d89475c, 0xbe0aa61a, 0xba50f780, 0x3d181c30, 0x3d28e638, 0xbd48a928, 0x3ac5a04b, 0x3cbdce8d, 
    0xbd1d3275, 0xbd96d0c7, 0x3d081ef4, 0xbcc86ad9, 0x3b9c3379, 0x3c5a828b, 0x3d75bd30, 0xbdd89ef3, 
    0xbd3f842e, 0xbd107395, 0xbbb94b68, 0x3c828b15, 0x3caba41b, 0x3d1da865, 0xbad3bd4c, 0x3dbd85c2, 
    0x3d8d5521, 0x3db57a44, 0x3c8c8ad6, 0xbd56e137, 0x3c476234, 0x3d5e9e62, 0x3d0eebf8, 0xbd37f981, 
    0x3a925333, 0x3d38280c, 0xbd44a5f5, 0xbcadc1d9, 0x3c8b1958, 0xbc6147b8, 0xbdc16236, 0xbdb9053a, 
    0x3a6ddf1e, 0xbd96e76c, 0xbd40902f, 0xbcfac9d9, 0x3c305ca8, 0xbce65603, 0xbcc58928, 0x3d19f33c, 
    0xbd0515c8, 0x3bc3bf0d, 0x3d7466f5, 0x3d5ad643, 0x3d841c0e, 0xbd47dc15, 0x3cf446b1, 0x3ceb70a9, 
    0x3cada32b, 0xbce31e64, 0x3caa4aeb, 0x3d118e95, 0xbd03e132, 0xbd5e2e97, 0x3d444b0b, 0x3d7923cb, 
    0xbd562dbd, 0x3cd734e3, 0xbccdc614, 0xbd5a66b5, 0x3de809fa, 0x3d09dc71, 0xbd0f706b, 0x3c063c42, 
    0x3d716657, 0x3bb8ee3c, 0x3c84570e, 0xbb8d92a9, 0xbd9733a4, 0x3b5e2c59, 0xbc51d902, 0x3ce90ad0, 
    0x3d2cba79, 0x3de10b13, 0x3d6842f2, 0xbd64daeb, 0xbd091c30, 0x3ce9d42b, 0xbda8d5eb, 0x3c82f146, 
    0x3d0b7faf, 0x3c314baf, 0x3c65afaa, 0xb9ca2a40, 0x3cad1d24, 0x3dd26a61, 0x3df54709, 0xbcbf2eb2, 
    0xbd48732b, 0x3c97095a, 0x3da2592a, 0x3d9bb7a5, 0x3cf95ca0, 0xbd08c32a, 0xbdd2e66a, 0x3cb4d4bb, 
    0xbccb554e, 0xbca7626f, 0x3d1487f6, 0x3da5eb95, 0x3b2a045a, 0xbda0456f, 0xbda5ca5e, 0xbcd0b5f0, 
    0xbd3a640f, 0xbd212da3, 0x3d060e60, 0x3d189667, 0x3d16a84d, 0x3cc95c17, 0x3db23d43, 0x3ce30a04, 
    0x3df7f777, 0x3c495b36, 0xbd53d60c, 0xbd7ceab2, 0x3ca35901, 0x3d1fe238, 0xbcf92458, 0xbd1a03d6, 
    0xbdc05541, 0x3d0e66db, 0xbc8275de, 0x3abd885e, 0x3cd5dbd7, 0x3dcabf71, 0x3d0fe8dc, 0xbd8c8cdb, 
    0xbd9f5c2a, 0xbca838b0, 0xbca72937, 0x3d12db62, 0x3d815a67, 0x3d23fc20, 0xbce06466, 0xbd16e7b2, 
    0xbdf1596e, 0xbd8efa5e, 0xbda69fb8, 0x3d93a61c, 0x3e09716c, 0x3d918217, 0xbdbe72e6, 0x3d56ccd9, 
    0xbc10877c, 0xbc5f312e, 0x3bc06bb5, 0x3c98bb88, 0x3d27861f, 0xbd85bb97, 0xbd82b71d, 0x3ce55451, 
    0x3cb49daa, 0x3d2e1138, 0x3ba1d5cb, 0x3da337bc, 0x3d3f8bac, 0x3e11f94b, 0x3d8cbb0a, 0xbd6035de, 
    0xbd2281d2, 0xbb806094, 0xbe275127, 0xbd9ecf55, 0xbc8a74a8, 0x3d42cd8c, 0x3dff7c1b, 0x3daa2285, 
    0xbd39172b, 0xbd14215c, 0xbd87cb83, 0x3d4b5bf9, 0x3c06bf62, 0xbd552ea4, 0xbc986193, 0xbdd0d85d, 
    0xbd8c92a6, 0x3cbfb45a, 0xbd1ce00a, 0x3cdfee5f, 0x3cac4415, 0x3cf039b1, 0xbd212f51, 0x3d265c1f, 
    0x3d431ce4, 0xbd037155, 0x3d45b86d, 0x3c17b2d4, 0xbdd60d65, 0xbd37286f, 0xbde66089, 0x3ccbd17f, 
    0x3e0bbeef, 0x3d3de576, 0xbd488506, 0x3cf42df6, 0x3bfc7217, 0x3b18a69f, 0x3dacab96, 0xbcfc0da5, 
    0xbdb67fb4, 0xbdb1051f, 0xbde7e164, 0x3ccfba1b, 0x3ce78aad, 0xbb2dfb69, 0xb8f205c8, 0x3d8010f2
};

static const uint32_t _k21[] = {
    0x3fc2e2c4, 0xbf143bb8, 0x3ea77faa, 0x3da0086a, 0x40260fad, 0x405065e9, 0xc0b4b735, 0xc01c3671, 
    0xc000a1e5, 0xbfd5b1ea, 0x3f650a1c, 0xc00e1892, 0x4062e352, 0x4050987a, 0x402f70d7, 0xbf3372b6
};

static const uint32_t _k25[] = {
    0x3f27d200, 0xbf5b8446, 0x3f0fe9c1, 0x3ee10a8a, 0xbeef49f0, 0x3f457b0d, 0xbf3affb4, 0x3bedbb12, 
    0x3daa5720, 0xbd38d427, 0x3ea55b54, 0xbf8f7aa4, 0x3ee0aac7, 0x3eef90aa, 0x3ece741c, 0xbec4f978, 
    0x3de03e8f, 0xbee95ed1, 0x3f1a9f22, 0x3e29e4ff, 0xbe8c50e0, 0x3ee452f5, 0x3e47c3f5, 0x3e2b9f5b, 
    0x3e8879c3, 0x3ed6b922, 0x3e8db0e6, 0xbf5d2e4e, 0x3e5a7e95, 0x3e6cd4bb, 0x3e39970f, 0xbd912b38, 
    0x3d2d143a, 0xbed72d28, 0xbeccbf17, 0xbf16a1fb, 0x3c67e18d, 0xbf00a40b, 0xbe81d6eb, 0x3e562713, 
    0xbef627d5, 0x3f560eb8, 0xbde79b20, 0x3e00cb76, 0xbe3685db, 0xbee84172, 0xbe4c1aad, 0x3ea3cefc, 
    0x3e40bc71, 0xbdb87364, 0x3ea4561e, 0xbe79e624, 0xbef41769, 0xbf9d7602, 0x3f62b1bd, 0xbc17dec3, 
    0xbf0a3108, 0xbdd096af, 0xbf440b1e, 0xbeaa501a, 0xbef9fcb5, 0xbfaa15ff, 0x3f234773, 0x3ee30c2d, 
    0x3d8bc5c6, 0x3e22047e, 0x3f362703, 0xbe2aa479, 0xbf4567e6, 0xbf8cdb97, 0x3ef5e4b4, 0x3e12b1f0, 
    0xbe3ad645, 0xbec8609d, 0xbfa74d8c, 0xbf1722ba, 0xbe2bff96, 0xbf352bfd, 0x3f142b80, 0x3ee02092, 
    0x3e71b502, 0x3e93b385, 0xbd8580e4, 0x3f73f67e, 0xbf0a98e1, 0xbf68c318, 0x3ebbb887, 0x3d97ac2f, 
    0xbdb13ed6, 0xbec67261, 0xbf93409a, 0x3c07f2c2, 0xbdc9c261, 0xbf7850b0, 0x3f57d9b9, 0x3d4313b5, 
    0x3e8ebca7, 0x3eab5e1b, 0xbf24d22a, 0x3ed6c8bb, 0x3efdd8a4, 0x3f015cc8, 0xbdf2517c, 0x3f12dee3, 
    0x3d73b64f, 0xbe9df2bc, 0x3f441481, 0x3df00c82, 0xbef35f12, 0x3d679bd6, 0x3f6144a2, 0xbd31cd54, 
    0xbf707301, 0x3f3d8de4, 0x3e257288, 0xbea4f867, 0x3d20749f, 0x3e2911bc, 0x3e87fb30, 0x3e6d9aeb, 
    0x3e94c22c, 0x3f45284d, 0x3ea2108a, 0x3f3d36fd, 0x3cd178a6, 0x3e71cf13, 0x3e2a5dff, 0xbf0734cb, 
    0xbf7fea74, 0xbea33f58, 0xbe5d5f1c, 0x3e08ee27, 0xbea2a415, 0xbf16f2a8, 0xbe65cbdf, 0xbeea9a26, 
    0xbed16cf2, 0x3f29861a, 0xbe986520, 0x3e97dc9a, 0x3eab4119, 0xbf41ccab, 0xbe99c2a0, 0xbd119ccf, 
    0xbe158dc3, 0xbf215594, 0x3ef13a4e, 0xbf456140, 0xbeb9e5fd, 0x3ed620db, 0x3f62e6d0, 0x3cfebe9a, 
    0x3ec88851, 0xbe692f32, 0x3e9f1a73, 0xbe8bcee9, 0xbdb62b3a, 0x3f1600ea, 0xbefcec2e, 0x3d1f962a, 
    0xbf131fa1, 0xbee95842, 0xbf174d1f, 0xbe0ad045, 0x3e8cb08f, 0x3e94c047, 0xbdf6e837, 0xbe21ed37, 
    0x3e9ef451, 0xbf32fb26, 0xbe0435db, 0xbc8bcaa5, 0x3dd79f47, 0x3e279c72, 0xbf8936d0, 0xbe84077f, 
    0xbf4ef40e, 0x3f6b03e0, 0xbf32fe16, 0x3e58b486, 0x3f04fdfc, 0x3ef52005, 0x3e8b383a, 0xbeead6f6, 
    0xbf7c0228, 0xbe880ea5, 0x3ccea89e, 0x3f446e2f, 0xbda5869b, 0xbf1cb953, 0x3c8bb689, 0xbedb2d1e, 
    0xbedf0146, 0xbdc0d20c, 0xbeb4c70d, 0x3cf53846, 0xbe540b57, 0x3e937671, 0xbf005af5, 0x3ec9a604, 
    0x3e1e47f3, 0xbf1003d6, 0x3ed3d827, 0xbfd45c5a, 0xbf431a93, 0x3ea72427, 0xbfa39255, 0x3e55b269, 
    0xbf40cb94, 0x3ea4ba0b, 0xbd3c7751, 0x3e4f3cd5, 0x3dd2d556, 0x3ee64902, 0xbf3327fb, 0xbe4a8a6c, 
    0xbe9a0062, 0xbf07fce4, 0x3f29db60, 0xbf4bbde7, 0xbfba7e2b, 0xbe78557a, 0xbf1d09bc, 0x3e72b13b, 
    0x3d86a130, 0xbc8f6512, 0x3e114ef2, 0x3d60ac0e, 0x3dcb40f6, 0x3da4d289, 0xbf12aab1, 0xbf59cbb9, 
    0xbde9037f, 0x3e63a67e, 0x3eff332c, 0xbe540e8d, 0xbf309b96, 0xbf3478dc, 0x3e0236aa, 0x3ebc8c02, 
    0xbe48e494, 0x3dcdf3f3, 0xbf43667c, 0xbe236f1f, 0xbd0009b5, 0xbeabeb47, 0x3eaa6710, 0x3e053564, 
    0x3f092f6a, 0x3d0e27de, 0x3e0e254f, 0x3edf4ab4, 0x3f3a3c59, 0xbedb3f70, 0x3e24f413, 0x3eb53ac8, 
    0xbf785e6c, 0x3f24e201, 0x3e0828d0, 0xbe85d5cc, 0xbe8de550, 0xbe9105bc, 0x3e9db7a4, 0x3e03d683, 
    0xbe1e2ebf, 0x3f0347cf, 0xbfaff068, 0x3f25a1f9, 0x3f20f8a9, 0xbd6334f7, 0x3e873328, 0xbee2d15f, 
    0xbf218652, 0xbd18a364, 0x3e2e8bb1, 0x3ecdbf24, 0xbb0bee5b, 0xbecc93ed, 0xbed1406d, 0x3f318055, 
    0xbed01d36, 0x3e7cbd74, 0xbf2311e5, 0x3eba8db1, 0x3f87f338, 0x3e44271b, 0xbeda4301, 0xbf06312e, 
    0xbe4137ff, 0x3f6e578b, 0x3ee06443, 0x3f0c0493, 0xbef8b5b0, 0x3d92ce46, 0xbeb86482, 0x3e97ec39, 
    0x3c8c8858, 0xbf4e9e24, 0x3e9e0918, 0x3ea2429f, 0xbf41f180, 0xbf4aa260, 0x3f33c256, 0x3e301069, 
    0xbf369b18, 0xbe44f1e5, 0xbe1621f7, 0x3e58532b, 0x3d49f9cc, 0xbe847c3f, 0x3d8e623b, 0x3ecd730c, 
    0xbe8b4003, 0xbe7761de, 0x3e4530cc, 0xbe71ea5a, 0xbf4a9a82, 0xbe441aa2, 0x3f06927b, 0x3e1288a8, 
    0xbea8e52a, 0xbf818b68, 0xbc9bbc19, 0xbe651f17, 0xbf719093, 0x3e75480b, 0x3e91a11e, 0x3df76567, 
    0x3d40a841, 0x3f2efb8c, 0xbfbbc2bb, 0xbecb6614, 0xbbf707d1, 0x3f85c593, 0xbbda53b0, 0xbf1b4dba, 
    0xbe3446b2, 0xbf5c997a, 0x3ef0f143, 0x3f810b19, 0xbcb13301, 0xbf2f0cff, 0xbe379500, 0x3ed4caff, 
    0xbe09c4d2, 0x3eec8710, 0xbf0f7bc6, 0x3e2a607a, 0xbef11e56, 0xbe868e2b, 0xbf17e64f, 0xbf466040, 
    0xbd265a75, 0xbf655b1d, 0xbefd98cd, 0xbd1391f8, 0x3f0ec9e5, 0x3f1484ec, 0xbf403e1a, 0xbf0e55c5, 
    0x3ca0e47b, 0x3f00e5ec, 0xbe89364e, 0x3e8f000e, 0xbed1395e, 0x3ebf44df, 0x3e548d2c, 0x3eac291f, 
    0x3f5772ff, 0xbf392ec5, 0xbf524b57, 0xbec9f62d, 0x3ea0e298, 0x3f27e4a8, 0xbe0bffbe, 0xbe988fcd, 
    0x3f276984, 0x3f6b1411, 0x3e62f8e5, 0x3bd3b8c9, 0xbeb6da56, 0x3e0e01e8, 0x3ec819f8, 0x3f22e391, 
    0xbecd00d1, 0x3e514448, 0x3daa7f38, 0x3e601b78, 0xbf793e81, 0x3e182fef, 0xbf405b18, 0xbda00b1a, 
    0xbf0ef015, 0xbe969d78, 0xbe1f34a3, 0xbe6f3265, 0xbe66b0de, 0x3c42bd64, 0xbfa5d756, 0xbf7f4f8e, 
    0x3f0aaa7f, 0xbe0361cd, 0x3e1a7a11, 0x3ea0bb99, 0x3c019ba7, 0x3d29ae02, 0xbfa44be2, 0xbf838c53, 
    0xbf98ff9b, 0x3e46ef37, 0xbde3b69e, 0x3e0f9eb3, 0x3d6dfa1a, 0x3b6c8a11, 0xbef4c50e, 0x3ee6cb8d, 
    0x3d368132, 0x3f00c4e7, 0x3f5eb0c9, 0x3e912a94, 0x3e3109a8, 0xbf2788e1, 0x3f1969c2, 0xbf81571c, 
    0xbf9f8658, 0x3ed053a9, 0x3ecd2368, 0xbce5f91c, 0x3ed8ec44, 0xbe930eb1, 0x3f30d4c9, 0x3f4afc60, 
    0x3f5b4836, 0xbe3fd177, 0xbdb1b091, 0xbed3f852, 0x3e563038, 0x3ec02f73, 0xbef39218, 0x3e0080a0, 
    0xbf8d3feb, 0xbeb060ef, 0xbf5838c7, 0xbf3b73f0, 0xbe52ef80, 0x3f5e59bb, 0xbeba1e42, 0x3f29d1a7, 
    0x3f109c08, 0x3bf40a9b, 0xbf0d3978, 0xbea2a97e, 0x3e4d1eb2, 0x3ec4102c, 0x3eeeb4dd, 0xbe2e9b4a, 
    0x3d53bed5, 0xbebca3a0, 0xbe9ec481, 0xbe628eec, 0xbf6d8896, 0x3f05273e, 0xbf8dec9f, 0x3f5ddd04, 
    0xbf460bef, 0x3e738d87, 0x3e54523f, 0xbf00476a, 0x3e7ace14, 0xbef8b606, 0x3f5c2fd1, 0xbe9daa80, 
    0x3ded9028, 0x3f090fa0, 0xbf71892f, 0x3f93b6fd, 0xbf410c7b, 0xbd2bf8cd, 0xbf34e21c, 0xbf215a5a, 
    0x3e4fc47c, 0x3f569a8d, 0xbd66a49d, 0x3f04bb7b, 0x3d6b5142, 0xbddd9aa0, 0xbe81a6ee, 0x3e0cb9f3, 
    0xbf07a838, 0xbeb0453f, 0x3e5ce0e0, 0xbe602127, 0x3cead2ce, 0xbf71be26, 0xbf1af17f, 0x3f5e5438, 
    0xbdd31260, 0x3e368fba, 0xbd940153, 0x3f098210, 0x3ec041e5, 0xbf78b119, 0xbe804a1f, 0x3e8ec064, 
    0x3df83c0f, 0x3e5f6a7c, 0x3f122674, 0xbeb40487, 0x3df7ce16, 0xbf057201, 0xbecf9c97, 0xbe04771c, 
    0x3f1abffb, 0xbf09b2db, 0x3e321ec1, 0xbe4aeaa1, 0xbf03545b, 0xbf980865, 0x3de85f73, 0x3e422a55, 
    0x3dbe24d4, 0x3eb62315, 0x3e30a5dd, 0x3cb1b523, 0x3f07f6a8, 0xbe556027, 0x3dae6945, 0xbe8e4e4d, 
    0x3f5bff1a, 0xbf25e512, 0xbd9b686d, 0xbecc2f86, 0xbde08411, 0x3eaa68c7, 0xbbce627a, 0x3e308881, 
    0x3f1f41e8, 0xbf4b1fef, 0x3ec8865d, 0xbde7bc99, 0xbe89ae76, 0xbf3ae8d3, 0x3e922a79, 0xbdf97c78, 
    0x3f4815e4, 0xbd6fe4ed, 0xbe096221, 0xbf65ac1b, 0xbe729ed7, 0x3e7b3c18, 0x3e89af5e, 0x3e17d591, 
    0x3f15117c, 0xbe053e60, 0x3e05e8a5, 0x3e556d1f, 0x3d687e67, 0xbf829dee, 0xbe831c96, 0x3ec7cd5a, 
    0xbe554856, 0x3f40de01, 0x3f63c49d, 0x3dfbe52a, 0xbef9c11e, 0xbf178cbf, 0xbc8b3e2e, 0xbe4d6fd3, 
    0xbf2d3588, 0x3f912945, 0xbe8de258, 0x3e978e3f, 0xbf928536, 0xbe239a92, 0xbf40a107, 0x3e2228fa, 
    0x3ecc91f5, 0xbf3af217, 0x3f0d9940, 0xbe37e011, 0xbf260e1d, 0xbee1cb2b, 0x3e499eef, 0xbdec55d1, 
    0x3f08f295, 0x3f16fef3, 0xbd8f45e4, 0xbd9a5343, 0xbfa9467c, 0xbe9d061f, 0xbd72d497, 0xbf3141bb, 
    0x3e91dc7d, 0x3ee81104, 0xbef5c4eb, 0x3f4c5211, 0xbb12ee1a, 0xbf17a251, 0xbe0d7094, 0xbdd0410d, 
    0xbc7a59c2, 0xbee8bef7, 0x3dd23ece, 0x3dba0a3f, 0xbf224e0d, 0x3e9a4914, 0x3e2fbbb1, 0xbe1e76a1, 
    0x3e3e5bdb, 0x3ead4385, 0xbe9aade3, 0x3ec2c405, 0xbe8b2b90, 0x3f2bcbf6, 0xbf6ecd11, 0x3eb0e49f, 
    0xbf183f3e, 0x3edcfbb1, 0x3d5418bc, 0x3cafe9d9, 0x3ecc76d0, 0x3f430aa2, 0x3f23018e, 0xbe3a0d7a, 
    0xbf808fa1, 0x3f0c1b4c, 0xbea8e746, 0x3f444b45, 0xbf130fda, 0x3ea6e471, 0x3ec8d7fc, 0x3eb403a1, 
    0x3f269876, 0xbe419bf5, 0x3e227c7c, 0xbf61d836, 0xbdf25908, 0x3eb41ce7, 0x3e7431c3, 0x3bbf468d, 
    0xbf28f2b4, 0xbf1792c9, 0xbf7c0f47, 0xbed906a3, 0xbfb9efe2, 0x3ba359bc, 0x3edcb8df, 0x3e8f23c3, 
    0x3e538c84, 0xbeb753b3, 0xbf8be97f, 0xbefce622, 0xbdb671e0, 0x3eaefea5, 0x3d698d9b, 0x3efbe67f, 
    0x3f39adce, 0xbf2b9423, 0xbe99b8cc, 0xbf8f6ba5, 0xbfbdbe20, 0xbe2debde, 0x3f00f828, 0x3f655a26, 
    0xbf4af9a7, 0xbef4dda4, 0xbf945370, 0xbe71eed1, 0xbf75ed85, 0xbdc0812d, 0x3dd68e50, 0x3ea08f1e, 
    0xbde1b2d9, 0x3ed8238d, 0x3f27bd54, 0x3f9a5dcd, 0x3e848fa6, 0xbdd05943, 0xbe0e76e3, 0x3f20c904, 
    0xbee7abd7, 0xbbd56113, 0x3d344370, 0x3f00039d, 0x3f3abfa9, 0x3f295a49, 0xbe5f3ffa, 0x3f0329a1, 
    0xbe647998, 0xbe5993a4, 0x3dc63191, 0xbf28591b, 0xbc13359e, 0xbeed74e5, 0x3ed5eff2, 0xbfad81be, 
    0xbe627cf0, 0x3e9311b6, 0x3e9a3185, 0xbbd4054d, 0xbc51c624, 0x3e1f482b, 0xbf03f143, 0x3e881e45, 
    0x3eab62a9, 0xbf031e17, 0x3df67947, 0xbef8b6cd, 0xbf0c0e81, 0xc0001b52, 0xbe7ecc53, 0xbf882bfc, 
    0xbe5b41f2, 0xbd46afc0, 0xbf336080, 0xbf776736, 0xbef6e7ae, 0xbf0843c3, 0xbf087fd0, 0xbcfb6dd4, 
    0x3f00f411, 0xbdff59c4, 0xbf2aa22a, 0x3da3bac2, 0xbf4e16f9, 0x3efcb779, 0xbdc5ece1, 0x3edc0abf, 
    0x3f79c29e, 0x3e9634a7, 0xbdd3d21e, 0x3da3e138, 0x3e31c937, 0xbf01f816, 0x3e8c7c1e, 0xbdf1ba01, 
    0xbc9ee3b0, 0xbf1d30b2, 0xbfa63a48, 0x3f5b3f99, 0xbece2aec, 0xbf19b266, 0xbfb6643c, 0x3da55bb8, 
    0x3f013e42, 0xbe256da8, 0xbf187220, 0xbe3ae9b1, 0x3e413374, 0xbf101ec5, 0x3e5a1f1d, 0xbf1ea40c, 
    0x3c74667f, 0xbe22fef2, 0x3f4fcfc0, 0xbe501dd2, 0x3e182d16, 0xbf87e29f, 0xbfc21a1f, 0xbf86c716, 
    0x3d9cbbb9, 0xbeb18441, 0xbf921ec1, 0x3dcaa2b5, 0xbe6d202a, 0x3ee8e324, 0x3e33772a, 0xbf0023fd, 
    0xbe52b905, 0x3d0ef07c, 0x3eb593d8, 0xbe134d14, 0xbf2ffa85, 0x3f3e490e, 0xbf0a734d, 0x3f8e3426, 
    0xbe8467ec, 0x3e920b3c, 0xbea9833e, 0x3ef85fcf, 0xbf190150, 0xbeb7590c, 0x3d0023b2, 0x3e1a1309, 
    0xbf593bbe, 0xbf3ae7d2, 0xbe80ab32, 0x3dac47fd, 0x3b2dc20c, 0x3dba0e37, 0xbf07900f, 0x3e41282e, 
    0xbf462e57, 0x3ee7c4b7, 0xbe96a02f, 0x3f277123, 0xbe1dae36, 0xbfbdca4c, 0xbe113e6e, 0x3f0a7788, 
    0x3b850cc5, 0xbee21a22, 0xbf639ecc, 0x3ef250dc, 0x3f4dd7cd, 0xbed52f33, 0xbf08db21, 0xbf3bd955, 
    0x3dc23691, 0x3e8c2bd3, 0xbe65b74d, 0x3a9278b3, 0xbf00d551, 0xbee65509, 0x3de10c65, 0x3f617e7d, 
    0x3e9eec03, 0xbedf1f89, 0xbe8d24f5, 0xbe16f1da, 0xbed1ed7c, 0x3e0df82d, 0x3f02ca91, 0xbd4a3095, 
    0x3e3d1bdd, 0x3d9f0d8c, 0xbf115ff7, 0xbf0f6d00, 0xbe71a7c0, 0x3e359807, 0xbed4c95f, 0x3d3956cc, 
    0x3ee1928a, 0x3e9c5ebf, 0xbfa834f1, 0x3e3c2c25, 0x3e787102, 0x3f45c40f, 0x3f1b8d25, 0x3d4340dc, 
    0xbdc4a740, 0x3ec6d533, 0x3db2e777, 0xbdff1b17, 0xbed8d5d1, 0x3e6f66ec, 0x3f066df6, 0x3d4be8c0, 
    0x3e618baf, 0x3e9869cd, 0xbf6131c7, 0x3f8ecb99, 0xbdf538d5, 0x3e531c16, 0x3e137c1b, 0xbd4abc29, 
    0x3c67ec6b, 0x3f98ba44, 0x3e1fa8b1, 0xbe80defc, 0x3e31fa25, 0xbe04279f, 0x3dc5ae8e, 0x3f116343, 
    0xbe8f0ad7, 0x3e9231c6, 0x3ed06489, 0xbf557fec, 0xbf8b200e, 0x3f1d82ad, 0xbe8e6418, 0xbf18375a, 
    0x3ebd99e5, 0xbdbe3f85, 0xbf459576, 0x3f09b3d8, 0x3f198ec0, 0x3e7293d1, 0x3e4624ff, 0xbf30b263, 
    0x3da1a495, 0xbdd617c9, 0xbf4ad669, 0xbf04ffa0, 0x3e98f37a, 0x3e0bd80e, 0xbf4ce2ac, 0x3f0a0c40, 
    0xbe881f95, 0xbdf52c2e, 0xbf11db3f, 0x3dbc6b71, 0xbe9ccde9, 0xbf97e52e, 0x3eb5e24e, 0x3e1cb226, 
    0x3e5b2025, 0x3f11c5d6, 0xbf2b491a, 0x3f1eeda9, 0x3d4f16c5, 0xbe402746, 0x3d8facef, 0x3ee4f5bf, 
    0x3e3f146d, 0x3e539c35, 0xbe693840, 0x3eb67ea0, 0x3ea18068, 0xbebdee68, 0x3ef2bf3c, 0x3dd24a8f, 
    0xbf2f0024, 0xbef688d7, 0xbd63326e, 0x3d07a479, 0xbf41cc07, 0xbfa8f68e, 0xbe21bbdf, 0xbe8dca24, 
    0xbec9cdd2, 0xbe0e1737, 0xbfdbc8c2, 0x3d9ffa80, 0xbd16dba4, 0xbf127d3e, 0xbe8b9581, 0xbe69b6b5, 
    0x3d02fbb5, 0x3e08914f, 0x3ea2b268, 0x3ef3b42a, 0xbf8f74f4, 0xbeaa8b75, 0xbedabbd0, 0x3ef97c5c, 
    0x3e903c86, 0xbe97e080, 0x3e931859, 0xbf803f47, 0x3f1f4e6e, 0xbf18fa38, 0xbf173d41, 0x3dc69db1, 
    0x3ec90ce1, 0x3f197720, 0x3e8bb51d, 0x3dada2c3, 0x3ed75f1f, 0x3e055983, 0x3e42520e, 0xbd86b4ca, 
    0x3f81ac3b, 0x3f0b089d, 0x3f8efb94, 0xbfcc9891, 0xbc6444d1, 0xbe749fe4, 0x3f098cb4, 0x3f146d7a, 
    0xbf2a94b1, 0x3f253682, 0x3f21c6bd, 0x3f8643d3, 0xbf947e38, 0x3ed3112a, 0xbf4cb14c, 0x3f1b95af, 
    0xbf857dc4, 0x3ea2e642, 0x3e4d00d9, 0x3d9bbe92, 0xbf12e6fa, 0x3e0897a7, 0xbf72d34b, 0x3f118a74, 
    0xbf25f0bb, 0x3edca9a4, 0xbc77e819, 0xbeaa57ab, 0xbf0e0321, 0xbe33c6bb, 0xbf257f8e, 0x3dab36bb, 
    0xbd28669c, 0xbc83075d, 0xbf69956f, 0x3ea4e307, 0xbf1bfe8c, 0x3e265d5d, 0xbe906a24, 0xbf335fc6, 
    0x3f6db42f, 0x3e666cb6, 0xbdc4d1b5, 0x3e893704, 0x3f117d1c, 0xbe2d2136, 0x3ca2bfa6, 0xbfbbeb30, 
    0x3f29bde2, 0xbf1e36f0, 0xbf25958c, 0xbd01dc71, 0x3f00201f, 0xbeac18e1, 0x3f70b769, 0xbf63eeed, 
    0xbe81713d, 0xbdcb355f, 0xbd011f5f, 0xbf0c5175, 0xbfa696a8, 0xbd4e28e5, 0xbdb65765, 0xbf9a4487, 
    0x3f1b3a37, 0xbd842349, 0xbf1a6314, 0xbeb7c164, 0x3e03f85f, 0x3ed9142d, 0xbf86ea57, 0xbe96166f, 
    0xbebfba00, 0x3f39c690, 0x3dbb5515, 0x3e985ab7, 0x3edda5a8, 0x3e09f6cd, 0x3db01fd9, 0xbf04a5f6, 
    0xbf1c08a3, 0x3eb48e61, 0xbe52ca29, 0xbb334303, 0x3cdcf23e, 0x3e70f6d4, 0xbd1f45bd, 0xbf80a054, 
    0x3daa67f8, 0x3db1b897, 0x3e4492a5, 0x3ee25c29, 0xbe6f0b2c, 0x3f051648, 0xbe2900cd, 0xbe109d4e, 
    0xbd7427dd, 0x3e9cd965, 0xbf1340e1, 0xbef87994, 0x3ee3ac42, 0x3ecc2308, 0xbdced662, 0xbf2afc82, 
    0x3e541bce, 0x3ed6b407, 0xbe8dc380, 0x3e92e347, 0x3b4cdcd6, 0xbecf3386, 0x3ef1589f, 0x3dce6ed5, 
    0xbf22f9e8, 0xbeb43e2d, 0xbfafcaeb, 0xbf1cebdb, 0xbf079002, 0xbf273a37, 0xbf35fe66, 0xbebbef4f, 
    0xbf2a4fc3, 0x3eb7ad83, 0x3ea6e424, 0xbe84f269, 0xbe993d79, 0x3e0d559c, 0x3f1abb40, 0x3f005833, 
    0xbf122ad3, 0xbe42f90d, 0x3d7fa858, 0xbecc832f, 0x3d2befcf, 0x3e748e7e, 0xbe98db75, 0xbf5b62b5, 
    0x3e6f0e14, 0xbe3bb424, 0x3ebdf352, 0xbe3b5088, 0xbf089ecb, 0xbd381f8d, 0x3f4ac5cc, 0x3efd6905, 
    0x3d9a4976, 0xbf1164ad, 0x3f3dc54d, 0xbe7bfbc0, 0x3edf094c, 0x3ebce658, 0xbe555a48, 0xbe9df21f, 
    0xbe938879, 0xbc307e3c, 0xbf1965f0, 0x3f41c40f, 0xbf2a1d83, 0xbd81e283, 0xbf94e620, 0x3eed5442, 
    0x3d60fb31, 0xbf420ff8, 0xbf5fcb7e, 0x3ecd4220, 0x3d654218, 0x3e238dbb, 0xbf3334b5, 0x3f489f26, 
    0x3eaf3ca1, 0xbf02ac38, 0x3f23448b, 0x3e463d04, 0xbdb07e8c, 0x3deadfa6, 0xbfda4a7c, 0x3eb49a93, 
    0xbf46a8b0, 0xbf48925e, 0xbf2e8632, 0x3f2e5582, 0xbcf2694d, 0x3ed6d8a8, 0xbf1ce7fc, 0x3f1e1a5e, 
    0x3f03a570, 0xbe8c76d8, 0x3f3324a3, 0xbf49bf20, 0x3e4d638a, 0xbf2e0396, 0xbf0191c8, 0xbee37f41, 
    0xbefeac0b, 0xbf28b2f1, 0xbf99de53, 0x3f2669ad, 0x3e143f03, 0x3ed8e66e, 0xbcf80c83, 0xbed157e1, 
    0x3ed02764, 0xbe181010, 0xbf30f1b8, 0x3eaf492f, 0x3f1dddd6, 0x3cdd11b2, 0x3d9e9fed, 0xbe907c3a, 
    0xbf3d69ec, 0xbf0880db, 0x3ea5a966, 0xbd26063c, 0x3e86afca, 0xbca4e570, 0x3eb0a610, 0x3f4ec887, 
    0xbe6ee880, 0x3f009b8a, 0xbeab0554, 0xbdc6e214, 0x3d889a49, 0x3e74f9a4, 0x3ed6b791, 0xbe29019d, 
    0xbf01fa36, 0xbe405d46, 0xbd2ddd2b, 0xbd861c92, 0x3ef1c629, 0x3cea2429, 0x3e817fd0, 0xbda484ff, 
    0xbf3af3d8, 0xbdfa7d60, 0xbe2c34b8, 0x3ee85b8a, 0xbe03b537, 0xbe93adb4, 0x3dc45793, 0x3e3789a1, 
    0x3dacd84e, 0x3e4e52eb, 0xbe32e68c, 0x3e5a8c32, 0x3ede2033, 0xbf0e0a8f, 0xbd933bcd, 0xbf0a670e, 
    0x3f16357f, 0xbd09bcd4, 0xbf885731, 0xbea26aa1, 0xbee255d1, 0x3e10fd71, 0xbf774411, 0x3db7cb60, 
    0x3e2a1b18, 0xbf8a7c77, 0xbee22ed7, 0x3f25122d, 0xbe34aa86, 0xbf810a26, 0x3e9e4a8d, 0x3f4a0ab4, 
    0x3ebafa6b, 0xbdc9345c, 0xbf87bb47, 0x3f147611, 0xbf845323, 0x3e652306, 0xbe5bbcd9, 0x3f813761, 
    0x3e9522d0, 0xbf94f5e7, 0x3d5808d5, 0x3df6ca62, 0xbdaea667, 0xbede68f6, 0x3d6374f6, 0x3f0599e3, 
    0xbe48e179, 0x3bfc9dd8, 0x3f05e81b, 0xbe56044d, 0xbf885b4c, 0x3e536241, 0x3d374114, 0x3dd5a731, 
    0x3d990145, 0xbe9ffd24, 0xbef0a5d9, 0x3d3d235d, 0xbed76c02, 0xbf53e2df, 0xbdf8b89f, 0xbde02ffc, 
    0x3d9b3c2f, 0x3f5ee1a7, 0xbe1e4a01, 0xbe1b0144, 0x3d93f50d, 0x3caa1eb0, 0xbd0e59f2, 0x3f095609, 
    0xbf20d062, 0x3e426290, 0xbecf9668, 0x3f06bca7, 0xbf616843, 0xbee9977e, 0x3e217c09, 0x3f00e816, 
    0x3f1c12dd, 0xbd649335, 0xbe5bbeae, 0xbe123c88, 0x3e5fff26, 0xbf1f6709, 0x3c267314, 0x3ec71b3a, 
    0xbe560e2e, 0xbd1af7ce, 0xbe3e83a1, 0x3df1c603, 0xbf949392, 0xbf40dc8b, 0x3d81ec67, 0xbea8899d, 
    0x3f83491f, 0x3eed6843, 0xbe90e1fd, 0xbdf5121e, 0x3ee4a838, 0xbf292f64, 0x3e40b87c, 0x3e3f6845, 
    0xbce8351c, 0xbf01b639, 0x3f08ce5c, 0x3c13a7ab, 0x3e256611, 0x3e0cb523, 0x3e9faa3f, 0x3e0d2454, 
    0xbf712778, 0x3f2e66e9, 0xbe206428, 0xbe19090b, 0xbd813adf, 0xbf9f8372, 0x3ee1549a, 0x3d6566fe, 
    0x3f1f52b2, 0x3f299081, 0xbebbf994, 0xbeac5063, 0x3f0a94c4, 0x3efe74a6, 0x3f0247ca, 0xbe7b2f74, 
    0xbf819c8c, 0x3eee84c0, 0x3ee579f6, 0xbe99b75e, 0x3d0c7df7, 0xbf676145, 0x3e8b6fb9, 0xbe0b0b7e, 
    0x3f2bb21f, 0x3efa7f63, 0xbde309e3, 0xbe60ad33, 0x3e16c79c, 0xbe6982b6, 0x3e96cb6f, 0xbe4e4da2, 
    0xbfb92272, 0x3e04bfa2, 0x3e06c177, 0xbe6f8467, 0xbdaabd52, 0xbf74f833, 0x3d86d10e, 0xbcee1e8a, 
    0x3e077662, 0x3ee01180, 0x3eff1576, 0xbded34a5, 0xbf1116e0, 0xbf74b692, 0xbd884417, 0xbb5a2756, 
    0x3e7ed9b8, 0x3eb56507, 0x3e4ee1b9, 0xbefcc9cb, 0xbef15471, 0xbe3e5bed, 0xbee5b817, 0xbe954b7e, 
    0x3d9ca32a, 0xbf053d54, 0xbc82a368, 0xbe5f2f5e, 0x3f3854d3, 0xbe5551f1, 0x3dd008b1, 0x3f3431e3, 
    0xbcb8d9c2, 0x3d1b55c7, 0xbf6edd8f, 0xbcd1dc18, 0xbe8a7aa8, 0xbf8631bc, 0xbe921edc, 0xbd86ace2, 
    0x3eba6adf, 0xbe59635b, 0xbbbee85e, 0xbed076f7, 0xbda7ef7f, 0xbf978173, 0xbeb5801a, 0x3f36fad8, 
    0x3e056b44, 0xbeb1428d, 0x3e38d0ff, 0x3e1b3b54, 0xbf74f008, 0xbf3d615d, 0x3ebe6902, 0xbecc7141, 
    0x3eface35, 0x3d3da631, 0xbe9fa0b2, 0xbe9145b1, 0xbf9132b6, 0xbf138f0a, 0xbe8c86f5, 0x3eca51e7, 
    0x3e788436, 0xbd93a8fc, 0x3f06b6de, 0xbf56f1fe, 0xbf0924e0, 0xbeaef12e, 0xbf8617e6, 0xbf888cd3, 
    0xbde22647, 0xbe188e2b, 0x3ec9d8f0, 0xbe819c06, 0x3edd8f78, 0xbfb2f514, 0x3e580e22, 0x3e1f5fc7, 
    0xbe4843c4, 0x3e0ad83d, 0x3f1975c4, 0xbf9f139a, 0x3cd66df2, 0xbdde62b0, 0xbf5f6126, 0xbf37c691, 
    0xbf052876, 0xbd59bc3b, 0x3de29026, 0xbec96f2a, 0x3f02cfcd, 0xbf86bad5, 0x3ecc3468, 0xbd084d90, 
    0x3c2a8848, 0x3e5dff72, 0xbd91d789, 0xbf853bc9, 0x3ebf2b59, 0xbf1268c5, 0xbd685bca, 0xbf59f9c3, 
    0x3c413d95, 0xbda86f8b, 0xbbd92281, 0xbea84951, 0x3e569920, 0xbea6233b, 0x3f25bcf4, 0x3e08e425, 
    0x3dd5d921, 0xbf759334, 0xbed55c87, 0xbe84ad38, 0xbe0e8f48, 0xbe19ef25, 0x3e60e9d9, 0xbf8d6dea, 
    0x3d96499a, 0xbeec82b8, 0x3c8f4a79, 0x3ef3f33a, 0xbf5294af, 0xbe4febf8, 0x3f047d3a, 0xbd6e6188, 
    0x3eb8a96c, 0xbf97c3ad, 0x3f0db1fb, 0x3f1cd4c5, 0x3dce1c26, 0x3f0d4085, 0x3efdbe42, 0xbf6d3b02, 
    0x3ea24a0a, 0xbea6eb1f, 0xbeb4f61b, 0x3ea1b7cd, 0x3e6269f5, 0xbda60a40, 0x3e6bb111, 0xbf198c2c, 
    0x3e1de0dc, 0xbfc39dd5, 0x3e3ea122, 0xbe5cba72, 0xbf203f83, 0x3dd3665f, 0x3ede3bd4, 0xbf53eba7, 
    0x3f04f4c7, 0x3e6106a8, 0xbce6c957, 0x3edc569e, 0x3e9cd40e, 0xbe02ea1b, 0xbee6a0eb, 0xbd874417, 
    0xbd8f1890, 0xbf57e0e1, 0xbe22ddee, 0xbe9fe2a8, 0x3eb057da, 0xbec67a13, 0x3d8b413b, 0xbf582168, 
    0xbf4e858c, 0xbd9ab960, 0xbd440277, 0xbe178d2b, 0x3f90296a, 0x3e94255f, 0xbe16a9ec, 0x3e865f34, 
    0xbd8d0854, 0xbd8f5be9, 0xbf524aa9, 0xbf052fbb, 0x3dbbc151, 0x3dd748df, 0xbf0b4a1f, 0xbf1b6203, 
    0xbf010635, 0x3da3fa1f, 0xbe2dffcf, 0xbeec75a6, 0x3e983651, 0xbe0b733e, 0x3e6652a6, 0x3f00d14b, 
    0x3a853133, 0xbd876a57, 0xbf577275, 0xbe339d9c, 0xbdf87bb5, 0x3d71d43a, 0x3d993e90, 0x3ebea342, 
    0x3ee4e363, 0x3f09b733, 0x3e663828, 0xbecdfa16, 0xbed0787b, 0xbf70e828, 0x3d96436e, 0x3e86afd7
};

static const uint32_t _k28[] = {
    0x3e0e73c3, 0xbddcd936, 0xbcadb4d4, 0xbd3a0b8b, 0xbd825345, 0x3be69d2c, 0x3a7a81ac, 0xbcdaa40d, 
    0x3e2b4444, 0x3dacabca, 0x3d87e092, 0x3cb00238, 0x3d6ff97c, 0x3dadc5d2, 0x3de05f4e, 0x3e10f395, 
    0xbc1fabca, 0xbc77f082, 0x3d908f13, 0xbd4d8584, 0x3c2dff73, 0x3d850fcb, 0xbd5e3605, 0xbd6f8b71, 
    0x3c6cc589, 0x3d502980, 0x3c05b2b8, 0xbd7e2644, 0x3da3eb98, 0x3dd6969c, 0xbd846335, 0x3de7a5b8, 
    0x3d345219, 0xbd25a4fa, 0x3ddfc02a, 0xbdf16446, 0xbd8d6489, 0x3d4c3492, 0xbdcd5607, 0xbd27122f, 
    0x3d5efb71, 0xbd0e22f5, 0x3d2a74aa, 0x3d1a63f4, 0x3bf2b47a, 0x3d425b32, 0x3c61c82a, 0x3a9e6f68, 
    0x3a717b1e, 0xbd1db638, 0x3c56e8b5, 0x3d976d25, 0x3cdb9bbc, 0x3d23d0f5, 0xbd63738a, 0xbd0181e8, 
    0x3da4eadf, 0xbc555feb, 0x3d3dfc23, 0xbc158c03, 0x3c3b3ac9, 0x3db9c7fa, 0xbde33214, 0x3d56cc24, 
    0xbd1cf252, 0xbcab83b5, 0x3d415cec, 0xbcd5e20e, 0x3c011b20, 0x3c9d6e80, 0xbd02a99a, 0x3cbcb678, 
    0x3d984675, 0x3bc017c3, 0x3dc4ceaf, 0x3d62df0b, 0x3bb8349a, 0xbe18d58c, 0xbcfd3a85, 0x3d4bb0f7, 
    0xbcf47305, 0xbe0044d5, 0x3d4ad018, 0x3e1daf66, 0xbdc61a98, 0x3ccb5015, 0xbc5d6bb9, 0xbdeee050, 
    0xbc2c5b9b, 0xbcd3e1a8, 0x3d777f33, 0x3cd218d3, 0x3d11b328, 0x3d9c0ace, 0x3da8af6b, 0x3c021fdf, 
    0xbc82e94f, 0xbe3e14da, 0xbe043732, 0x3e0accc2, 0xbd7e0f2f, 0xbd987664, 0xb895d662, 0xbd96d584, 
    0x3c7c1df3, 0xbd10dd72, 0xbe52a433, 0x3b451edd, 0x3e119ec9, 0x3e4305a5, 0xbde640b6, 0x3e3d5eff, 
    0xbe1de30d, 0xbc47c733, 0xbd8dd057, 0x3df135d4, 0xbdab110d, 0xbe1f18e8, 0x3da1caef, 0xbd3c9b3b, 
    0xbd47d1ee, 0x3d8fafac, 0xbd45378d, 0x3e0d6e31, 0x3c6b6feb, 0x3d4ccd4f, 0x3ce971e7, 0x3d05d481, 
    0x3cb86b1f, 0xbe5bfe87, 0x3e3878e6, 0x3ddab6fe, 0x3e0a11f6, 0x3d49a2e3, 0x3bcabdbd, 0xbd89ad08, 
    0x3ac5cc69, 0x3dc2a8c7, 0xbdcf304c, 0x3d633bd4, 0x3c991754, 0x3e4df7af, 0x3d3146eb, 0x3db17f6e, 
    0x3d85b4c0, 0x3d6b1fcc, 0x3deca64f, 0xbcbecb42, 0x3bd7cc78, 0xbe14e1ed, 0xbe4b03f6, 0xbde429dc, 
    0x3d001bdf, 0x3c7443aa, 0xbe117023, 0x3da92cc3, 0x3d1aaa07, 0xbe4f75d5, 0x3d29fe35, 0xbd937fa0, 
    0xbd064041, 0xbe23fa27, 0xbd8e828e, 0xbd857984, 0x3e61fb7b, 0x3d2f585a, 0x3dab9305, 0x3e0830e2, 
    0x3dd9f47f, 0xbeae888f, 0x3dc38f4d, 0xbd478425, 0x3d950a68, 0x3e01b5aa, 0x3e4f87c0, 0x3dc1988d, 
    0x3d96e426, 0xbc2becbc, 0xbcf5460a, 0x3d9083cf, 0xbddb0ab5, 0x3c7e150f, 0xbe11da81, 0xbdc09f9f, 
    0xbe09b658, 0xbdce1464, 0x3d45ae05, 0xbdfb1a57, 0x3d324986, 0xbdd2af4c, 0x3d81bfaa, 0xbd5005c7, 
    0x3e205381, 0x3dd829ed, 0x3e2ba454, 0x3d8e9d81, 0xbc28220e, 0x3c895963, 0x3c0fa1ec, 0xbce52163, 
    0x3e03ab09, 0x3e4165af, 0xbdd9f355, 0x3ce9ecb2, 0xbe071dd6, 0xbdaff1b2, 0x3d7204e6, 0xbdc006d4, 
    0x3e5e509e, 0x3caa1dcd, 0x3c132765, 0xbd00be35, 0xbe467565, 0xbd38085a, 0xbd1a661c, 0xbbdf10b0, 
    0x3dd8f675, 0x3e245f86, 0x3bc49d8f, 0xbca33821, 0x3cce8353, 0x3dbe0a65, 0x3cdb9292, 0xb978ce4b, 
    0xbd758cc4, 0xbdea7f25, 0xbbd24ca8, 0xbdb9f453, 0xbd9e1162, 0xbd4467d6, 0xbce73566, 0xbe37ead5, 
    0x3d63ceb5, 0x3daf1d80, 0xbc2f75d1, 0xbd4a0aff, 0x3d35b666, 0x3d9c4479, 0x3db64e4d, 0x3bae799f, 
    0x3dec3de4, 0xbd58c8fd, 0x3dc37904, 0xbd5af683, 0xbe3a40bd, 0x3d207ad1, 0xbd8fb420, 0xbb7dcf2f, 
    0xbd7d0cbc, 0x3d197186, 0xbbacdd67, 0x3c9777e3, 0x3dae1206, 0xbd3d77d9, 0x3d54bcb6, 0xbd0a0c51, 
    0xbde65e87, 0xbde8700f, 0xbe04c141, 0xbd867d70, 0x3cdca045, 0xbd9523de, 0xbdff365d, 0x3e31e675, 
    0xbd9c423f, 0xbae5fee1, 0x3c9ff2db, 0xbe24c118, 0x3ceac209, 0xbd9534be, 0xbc19090c, 0xbe5ada7a, 
    0x3d83f26a, 0xbca94d7e, 0xbd5c8864, 0x3e8a3d75, 0xbd1f13c2, 0xbd1b34bd, 0x3d313a7d, 0xbe0c0519, 
    0xbdcf5f20, 0xbdb84f8e, 0x3dda33b2, 0xbd7f6b92, 0x3cd2b9f2, 0xbd09297e, 0x3d110f36, 0xbe015467, 
    0x3d71fd3d, 0xbc00ed57, 0xbcc944b2, 0x3cd8e9dd, 0xbda62040, 0x3dafc850, 0xba9d8dfb, 0xbd9749e2, 
    0x3d5fa3b9, 0x3d862099, 0xbd54b739, 0xbdb7e243, 0xbd54683f, 0x3e009448, 0x3e18f9c2, 0x3d933b6f, 
    0xbd2ef1d2, 0xbd20bb97, 0x3de9e844, 0xbd9f8e56, 0x3ca7c05d, 0x3dd2af03, 0x3da0315f, 0x3e3090e9, 
    0xbcdd3111, 0xbcd97e6d, 0xbc8f1dc8, 0x3e4f54d1, 0xbd37c64d, 0x3da799bb, 0x3d550b27, 0x3d49addb, 
    0x3db9821f, 0x3d0709da, 0xbdb56608, 0x3de129a5, 0xbc837a0e, 0xbe1c81de, 0xbe0559d7, 0xbc817867, 
    0xbc7b7acf, 0x3d21c356, 0xbda256b2, 0xbd2f1dd4, 0xbce78a43, 0x3e8b8e6f, 0x3e20ee62, 0x3e18853c, 
    0xbdf12edf, 0xbd88a143, 0x3df9f017, 0xbe132a19, 0x3bafea48, 0xbe044815, 0xbdd90cfe, 0x3b4efcd7, 
    0xbd9499c2, 0xbdfb98d6, 0xbe08c4ce, 0x3d057c82, 0x3ddd5e74, 0x3e5ad91c, 0xbe3bd654, 0xbdc660a6, 
    0xbd95e068, 0x3de26718, 0xbd3fcee7, 0xba0b91e9, 0x3cd540f1, 0xbde08e50, 0xbd0a2ac5, 0x3e19957e, 
    0xbdcec10c, 0x3ddc27b7, 0x3dd26208, 0xbd1ce8ff, 0x3ccdee64, 0x3e43e2a8, 0xbcda1efc, 0x3d9a85ce, 
    0x3d319d05, 0x3cf2f05b, 0x3e1a218c, 0x3df4329e, 0xbc9a706e, 0xbe56e1d5, 0xbcf8c69c, 0x3c44c826, 
    0xbc8d8806, 0xbd88212e, 0xbd00e12a, 0xbdd1523d, 0x3e336aac, 0x3e30b45b, 0xbe6ecc66, 0x3da5e2a5, 
    0xbd7def76, 0xbe0b0868, 0xbc684721, 0xbde05cc0, 0xbd3d8803, 0xbd55ae1f, 0x3d8814ad, 0x3c28e0b4, 
    0xbd88b53f, 0xbda4bdab, 0xbc7f7fd6, 0x3d4b655d, 0x3d940c33, 0x3b50505f, 0x3d3c585c, 0xbe089acb, 
    0x3d3ae092, 0xbbf9a521, 0xbd5f6459, 0x3d142ce5, 0x3d9a05bc, 0xbd8c6c7f, 0x3ae7057b, 0x3ca6c544, 
    0xbd8469ab, 0xbc96d3bc, 0xb9354cfc, 0xbd885309, 0x3c8bd0e4, 0x3c9d40c8, 0xbdc61eec, 0xbd9c6e5b, 
    0xbc949818, 0xbe0d8fca, 0xbcf8125b, 0xbcaa1038, 0xbd81e5fc, 0xbd8156d8, 0x3d3f653d, 0x3e045998, 
    0x3d1d5ec9, 0x3e0b3e88, 0xbca2fca1, 0xbd0ee259, 0x3d305460, 0x3abacd10, 0xbc94f7cd, 0xbbbb5663, 
    0x3dbc6f6c, 0x3e1f4e82, 0x3db19086, 0x3dae5d11, 0x3e2b4b69, 0xbce91392, 0xbb9c0c58, 0x3c819e52, 
    0xbcd02c2a, 0xbcfc05f2, 0x3e15a4f2, 0xbd642534, 0x3dd4609c, 0x3d9bfddf, 0x3d0e50cf, 0x3d220a04, 
    0x3d7f95c0, 0xbe679af9, 0xbc984122, 0x3da5b80e, 0xbe0d4724, 0xbdc1bd29, 0xbd8ad9dd, 0xbcfd0b23, 
    0x3bced165, 0x3dfdd5c2, 0x3b8a258d, 0x3d7eeac4, 0x3d5ebc0e, 0x3da53523, 0x3c98d1ea, 0xbd3f429c, 
    0x3db96d90, 0x3c8b3e0b, 0x3c73a405, 0xbdcce1c8, 0xbd23d4f1, 0x3d816705, 0x3c95920d, 0xbbf83bfc, 
    0x3d7c3896, 0xbcba19bb, 0x3d99460a, 0xbddc31e1, 0x3d004a49, 0x3b178df1, 0x3d936855, 0xbd995d9c, 
    0x3dae0f0b, 0xbe081763, 0x3ddb0f00, 0x3c46aeea, 0xbcaa4dae, 0xbe20d316, 0x3d093759, 0x3de84bcc, 
    0xbc5c798e, 0x3d9638fc, 0x3cb3b8c9, 0xba6011d0, 0xbd968b22, 0x3d04ce62, 0x3dab3ada, 0xbde7f9d4, 
    0xbd5dbe88, 0xbd446866, 0x3b98630c, 0x3dba2a1f, 0xbd409f28, 0xbdacb507, 0x3ddcbb92, 0xbe29773e, 
    0xbbebc225, 0x3d6a2b7b, 0x3c574bc8, 0xbd8801f6, 0xbe131497, 0xbd0825e9, 0x3e26c17c, 0xbd01c945, 
    0x3dce0f0f, 0xbe24924e, 0x3e150bf6, 0x3d92633a, 0x3c8f371b, 0xbe4295de, 0xbd609189, 0xbd721f98, 
    0xbc18c006, 0x3c2b0abe, 0xbd666ac2, 0x3e8eaee6, 0xbc8f1642, 0x3dd6f7f9, 0x3e036ca7, 0xbd61b677, 
    0x3d28587f, 0xbdad4bc9, 0xbc56bb05, 0xbbbdc62b, 0xbe52b5b2, 0xbdc54b97, 0xbe004c28, 0xbd925083, 
    0xbd2e7fe5, 0xbd42ad1e, 0xbe1ac2e0, 0xbc9b729d, 0xbe012068, 0xbc787647, 0xbda217f9, 0xbd9068a8, 
    0xbdde77ed, 0xbd029bd6, 0x3d85201f, 0x3d6680d1, 0xbd92111e, 0x3e2debe3, 0xbb527bfa, 0xbdd2b4c2, 
    0xbcebca77, 0xbe3627d0, 0x3ce2d667, 0xbc9efb08, 0x3d78d415, 0xbd7f39ec, 0xbd52c650, 0xbd8680e4, 
    0x3e67459c, 0xbdb81960, 0x3c0155f0, 0xbc2a506c, 0xbc4ae25a, 0x3de2f5cb, 0xbdd56cf5, 0xbdf5251e, 
    0xbdfe6c56, 0x3c8dcec1, 0xbdbdcf07, 0xbdd57d6a, 0x3da9c1de, 0xbe649ae9, 0xbd085df8, 0xbda037f3, 
    0x3c16fc66, 0xbe073063, 0x3e13241c, 0xbcbc14d1, 0xbe35556d, 0xbc5a9f30, 0x3dff7d3b, 0xbd5fc21b, 
    0x3db488b8, 0x3d900ea8, 0x3d00f9ef, 0xbdeb2c70, 0x3dc08c07, 0x3e4a2f0c, 0x3e3cd15b, 0xbd1ad6f9, 
    0xbd89b579, 0xbd154446, 0xbe0cfefd, 0x3dfb5dc1, 0x3df9748e, 0x3c5beba2, 0xbd872565, 0x3d71bca8, 
    0x3cac005f, 0xbcb762fe, 0xbc2d7af8, 0x3ccbaf5c, 0xbd81c23c, 0x3cfcf726, 0xbb92dac9, 0xbd769e77, 
    0xbd885644, 0xbdf0f09d, 0x3d0d5670, 0xbcc58dd4, 0xbe1bd859, 0xbe5d7745, 0xbd4808fe, 0xbce0a609, 
    0x3cbe5efe, 0x3e1c7f75, 0x3b99aea9, 0xbcd9ae8c, 0xbda849c1, 0x3b7c490e, 0x3dcb197d, 0x3d99f656, 
    0xbd8ca43c, 0xbda0a72f, 0xbdc4595c, 0x3e5879e1, 0xbe596c57, 0x3bdfc447, 0x3d2a359e, 0xbd1d8579, 
    0xbdf11d7b, 0x3d7d5a14, 0xbd539d78, 0x3d9d8bf5, 0x3d072242, 0x3d2c5e53, 0x3ca3b1ba, 0xbdd8fc86, 
    0xbd38d83b, 0x3dd0fa29, 0xbd79bdd0, 0x3d840e96, 0xbd871784, 0xbe40f68c, 0x3d3f962f, 0xbe05548e, 
    0xbda1f804, 0x3e27d35b, 0xbc15c103, 0xbc1665f8, 0xbdbf2027, 0x3dfb48ee, 0x3da51da3, 0x3bb84474, 
    0xbcfa90e0, 0xbdef7c59, 0xbd8ed288, 0x3d1401db, 0xbc064561, 0xbcbe08ef, 0x3ccd0afd, 0xbcf8d5ae, 
    0xbd8331c0, 0x3d55c252, 0x3d9ef9be, 0x3cc863c0, 0x3cd33220, 0xbcbf44c4, 0xbd942c0d, 0xbe2efc2d, 
    0x3dd48a1c, 0x3cec672b, 0x3d9de020, 0x3de9bce2, 0x3cb57088, 0x3cdece1c, 0x3d230aeb, 0xbdb0c3fb, 
    0x3de4e002, 0x3ddcb0ff, 0xbdab6b5b, 0x3dc6c8c5, 0xbdbc262b, 0x3d972ee2, 0xbd637065, 0xbbb45a9a, 
    0xbd9eaf34, 0x3d616804, 0x3cd1279b, 0x3c73a356, 0xbc025e63, 0x3d0d2be8, 0x3dcd9bca, 0x3c94ca28, 
    0x3dd8210f, 0x3e2e15ed, 0xbddab3fe, 0xbd5dd316, 0xbd002cc7, 0xbb16b745, 0xbc2cd162, 0x3d99380e, 
    0x3da65cbc, 0xbcaf428e, 0x3ba64ed6, 0x3cfd1e77, 0x3c0b139e, 0xbc805162, 0xbd39a5fb, 0xbccb49fd, 
    0xbdc6153b, 0xbd14e9fe, 0x3d1b8ffc, 0x3de738bc, 0xbcdfe2dc, 0x3d5a468f, 0xbda8904c, 0x3d22452d, 
    0x3c880a9b, 0x3d35041a, 0x3d84a3c4, 0xbc4a1d08, 0x3d91d97d, 0x3cedb56d, 0xbd0e58d1, 0xbcab8109, 
    0x3ce0b671, 0x3d9f22f5, 0x3d1314aa, 0xbd83b966, 0x3de44f38, 0xbd2848e9, 0x3d66aad1, 0x3d719a98, 
    0xbbecc477, 0x3dae4865, 0xbde0a0dc, 0x3df45182, 0x3ca8ef38, 0xbd0742b3, 0xba82aa77, 0xbc921f1c, 
    0xbd93d0d3, 0xbe154690, 0x3e0df85f, 0x3df73bd1, 0xbdce60aa, 0xbd53cb3f, 0x3df36547, 0xbd509c88, 
    0x3da4a4d5, 0x3d50f442, 0x3d481af1, 0xbd80a2ee, 0x3d92ebf7, 0x3d07461a, 0xbdd5cb06, 0xbd4dabe8, 
    0xbdf68341, 0x3e2c4d2d, 0x3e208ab2, 0x3dbc3363, 0x3e8a215e, 0xbbe114bc, 0xbcdced1a, 0x3d5c2791, 
    0x3c080751, 0xbd4faf2b, 0xbc380388, 0xbd4052f7, 0xbca23f1a, 0x3d68e286, 0xbdd87bbf, 0xbd122dc4, 
    0xbd5536b5, 0xbcf8d7bb, 0x3d9e5c33, 0xbd36fa84, 0xbd08b62a, 0xbdaaa18d, 0xbe2de0a9, 0xbd556cff, 
    0xbdd887cd, 0x3c290cbf, 0xbd41ad7c, 0x3dc685c0, 0xbd8ccbb5, 0x3c8804b4, 0x3deba611, 0x3d4367eb, 
    0x3c650d03, 0xbd948212, 0xbd007c85, 0x3caa2373, 0xbce359fa, 0xbce8dddc, 0xbdad2221, 0x3cf6378f, 
    0x3d9c7300, 0xbd99f500, 0xbb2b9fc1, 0xbce1541a, 0x3bbce802, 0x3da725bb, 0xbcbbb873, 0x3c88ee07, 
    0xbd41bd86, 0xbd44a24b, 0x3dadea66, 0xbd1db9f7, 0xbd910112, 0x3d66eec9, 0xbe3ceba4, 0x3cefaf03, 
    0xbda04d8e, 0xbd1c0daa, 0x3cd8c683, 0x3c3b7c46, 0xbdb21750, 0x3c907971, 0x3dac62a7, 0x3e0305d1, 
    0xbc644d91, 0xbd8dd4c2, 0x3d7b7529, 0x3c66d0df, 0xbc475f04, 0xbceb97d1, 0xbd484d32, 0x3d0a6982, 
    0x3de40905, 0xbdcf9e08, 0xbd0a213b, 0xbc8e52eb, 0x3ba46473, 0x3e066843, 0xbd2b2dc0, 0x3d151f1a, 
    0xbd976619, 0xbd828d29, 0x3cd3cefe, 0xbcc409ea, 0x3db231f3, 0xbcd31f30, 0xbe2a6ce9, 0x3c127c10, 
    0xbe01d7e5, 0xba1c5609, 0x3c87d993, 0xbd8be693, 0xbd9e147b, 0x3d75fe2d, 0x3d1d6b4c, 0x3da64e58, 
    0x3c26b0c1, 0xbde286a8, 0x3ca3bc05, 0xbc7f89e1, 0xbbf54c1e, 0x3d3e36a2, 0xbdd04aa5, 0xbc16507d, 
    0xbd3bfb38, 0xbe6fa654, 0xbb6c81f9, 0x3db33599, 0x3ae7de53, 0xbe9ae815, 0xbd47f793, 0xbc57f98a, 
    0x3b2b5114, 0xbcc99f05, 0xbd4ff5dc, 0x3d99a07a, 0x3ce9357b, 0xbd37150e, 0xbcfd3a76, 0xbe52f861, 
    0x3dc200ee, 0x3d4983ae, 0xbd82532e, 0x3db18ad1, 0x3e016f25, 0xbe8123c8, 0xbddcb0c0, 0x3cfe21ba, 
    0xbcb163bb, 0x3de68931, 0x3a831396, 0xbe2988e9, 0x3d08834b, 0x3da6bd63, 0xbe2cb946, 0xbd11313c, 
    0xbd219274, 0xbe1b5af9, 0x3dad18e3, 0xbe38b4b1, 0xbc58e85e, 0x3c68974b, 0x3d99256c, 0xbd99b595, 
    0xbe0b6829, 0x3d56632f, 0x3d1b742e, 0xbd94dfff, 0xbd12904b, 0x3d1ded01, 0x3dcd218a, 0xbdaafd54, 
    0xbd1dd849, 0x3d33740c, 0xbe60ba39, 0xbe44f870, 0x3d184bba, 0xbdcf0e22, 0xbdbf54b9, 0xbe3c95eb, 
    0x3d303847, 0x3d6c1647, 0xbdb33a84, 0xbda18dd6, 0xbc4bc242, 0xbcfa27a5, 0xbd151d0b, 0x3cc9bfc1, 
    0x3d16e219, 0x3d0baf77, 0xbd2bb7b5, 0xbe16efbd, 0xbda37b87, 0x3ca2d126, 0x3e1cc8d3, 0xbe2a4eb2, 
    0xbc9e4016, 0xbddab42c, 0x3dd26be6, 0xbe5abecf, 0xbdbc95df, 0x3e152da3, 0x3d84e568, 0x3b8e9faf, 
    0xbd706b5e, 0xbd767c92, 0xbd3ad890, 0xbd794df8, 0xbd0034d5, 0xbe01b093, 0x3994b2d7, 0x3d6b0721, 
    0xbdf0270d, 0xbe20e307, 0x3d26ef71, 0xbd03ad41, 0x3d3143eb, 0xbd0cd8d3, 0xbc5f8ddc, 0xbc98d489, 
    0xbd89e989, 0x3ce2132a, 0x3c9a8afc, 0xbc214314, 0x3c547e9c, 0xbd9bc6b0, 0x3c45439a, 0x3cfdb654, 
    0x3d2db13a, 0xbdd7e6c5, 0x3c545e6d, 0xbd221eb9, 0xbbc2da7f, 0xbdcadc0f, 0x3dcc5c35, 0xbd4553a2, 
    0x3e70ab23, 0x3d34bf1a, 0xbc859b8c, 0xbdd938aa, 0x3e039be0, 0xbc49eba7, 0xbd0666bc, 0x3d8d3917, 
    0x3b83c948, 0xbd798035, 0x3da547b9, 0x3bc9f1a0, 0xbdcf38aa, 0x3d4caf38, 0xbd9c6fe3, 0x3a952ea7, 
    0xbe034dea, 0xbd946ba8, 0x3c59968a, 0x3d43274a, 0xbc19792a, 0xbe10fb9a, 0x3d0be96a, 0x3d7ff2de, 
    0x3de580e2, 0xbc2b3e07, 0x3ca7dc09, 0xbdd67f3d, 0x3cf49f0e, 0x3b00602d, 0x3d50cc9b, 0xbd28e9d8, 
    0x3e183ee6, 0xbbac5d76, 0x3d240f48, 0xbd840683, 0x3db80fc3, 0x3d5fefe8, 0xbd7efd2d, 0x3d986a8f, 
    0xbda0a8d0, 0xbcc95dbe, 0x3da1a532, 0x3d11a96c, 0xbd3e9375, 0xbcaf3a29, 0xbc93a254, 0x3b8467b7, 
    0xbddc5924, 0xbd79bbbc, 0xbd83d75d, 0xbded7c10, 0xbcf791b0, 0xbda20d27, 0xbdd44f29, 0xbd17a7f3, 
    0xbd10bd7a, 0xbc013d67, 0xbc3d5715, 0x3cc0a754, 0xbcdf7492, 0x3d42d803, 0xbe2101ef, 0xbca2f67a, 
    0xbd86416e, 0xbbe2cc73, 0xbd3830e5, 0xbe01ec23, 0xbd3da4c7, 0x3d73f0c0, 0xbd97d57a, 0xbcb6f3c1, 
    0x3c8db938, 0x3d3b4217, 0xbb39b7a6, 0x3d8efd87, 0x3be30bb8, 0xbc8ccd27, 0x3d9a11d5, 0x3c95b1d0, 
    0x3c57dbbe, 0xbd643680, 0x3be3235a, 0xbe1cc7cc, 0xbe5aa2d1, 0xbe351250, 0xbd732760, 0xbd99f6d9, 
    0xbd0dbc30, 0xbd2a9fcc, 0x3d8b51cd, 0x3e22c9ad, 0x3e0710cc, 0xbcff7015, 0x3d5f2e8d, 0x3e1304bf, 
    0xbdad6df3, 0x3dddf034, 0xbaeb7e6f, 0x3e2d99e9, 0x3c5c8349, 0x3c1a190e, 0xbd899b52, 0xbca3f47d, 
    0x3d3a9ab9, 0x3db68ccc, 0xbcb70071, 0xbe0df46d, 0x3e0e4bda, 0xbddcc9ac, 0xbe5326e2, 0x3d3da94a, 
    0xbd964fe6, 0xbb885b10, 0x3c9f8484, 0xbe1791bf, 0xbde96f4a, 0xbcb08c54, 0x3d102ca8, 0xbcab0a2c, 
    0x3da78860, 0x3d473d6d, 0x3d5a0ff0, 0xbd2ee5b4, 0x3d267810, 0x3c74a061, 0x3e232680, 0x3e03f0e3, 
    0xbdd7b071, 0xbb144815, 0xbe8ed384, 0xbd843344, 0x3e6aeb2b, 0xbd120fc0, 0xbe19409e, 0xbd9c26ce, 
    0x3d3c1074, 0x3d2c1f6d, 0xbdc172f4, 0xbda731f1, 0x3cfe013c, 0xbdf0ef6b, 0xbe1f1dd1, 0xbd00b333, 
    0xbde4c782, 0x3d80668b, 0x3a743a02, 0xbb8a4ec4, 0xbdbf9a08, 0xbdc404df, 0x3dab9914, 0xbda093a7, 
    0x3d8f4586, 0x3e06967c, 0x3d3b8a7f, 0xbe00d392, 0xbe44accf, 0x3e775151, 0x3cf597e1, 0x3d2969fe, 
    0xbe460c1d, 0xbdf3257a, 0xbe616b58, 0x3ba55b59, 0xbc2f9579, 0x3c2d33d9, 0x3e49ea88, 0x3e08046b, 
    0xbcdf83b9, 0xbdbb9a80, 0xbdd6965a, 0xbd27e66a, 0xbd116053, 0x3cbca673, 0x3d05c358, 0xbc9c5dbe, 
    0x3c94ba1d, 0xbc82aa2d, 0x3d70f90f, 0x3ccf5ebd, 0xbe2f1474, 0xbb120fa1, 0xbdb1da7f, 0x3cfc3a1f, 
    0xbd044f65, 0xbc92840d, 0xbe2d9485, 0x3d07cc06, 0xbbc1db22, 0x3dc081c1, 0x3cd6cbee, 0x3d1b28fe, 
    0x3d20b552, 0x3c908198, 0x3dbe3c8c, 0xbdc7437b, 0xbd94d5fa, 0x3dc268d4, 0xbc0b1439, 0xbd2fcc3a, 
    0xbd3ea8eb, 0x3d0e9f2a, 0xbc56700e, 0xbd5ca3b1, 0xbd50b1aa, 0x3d113dfc, 0x3d8de8d0, 0xba3c7b4a, 
    0xbd56e235, 0x3b08d1a7, 0xbcd318af, 0x3d5f2f88, 0xbe3566d6, 0xbd675f2f, 0x3c2f09d9, 0xbc64592f, 
    0xbd487110, 0x3d452921, 0xbc94a41c, 0xbb6a208a, 0x3d99fdba, 0x3ce494d5, 0xbd2623e4, 0x3e258a6f, 
    0x3d5399b6, 0xbcf2b131, 0x3dc6fff1, 0x3d9f4a71, 0xbe037ffd, 0x3d54027e, 0xbc982426, 0xbc9a762f, 
    0xbdacc764, 0x3d3df63a, 0x3c6130dc, 0xbe10b339, 0xbd1335f9, 0xbcbeca68, 0x3cdb7706, 0xbd683955, 
    0xbdf4033e, 0x3ccb51e1, 0xbd8d8842, 0xbd450ede, 0xbe0bdcd6, 0xbd401891, 0xbae8de2d, 0x3b93189e, 
    0x3db39d15, 0x3c5f2610, 0xbb22841d, 0x3d42f5e0, 0xbb05460c, 0x3d967fbb, 0x3d876a0b, 0x3df00acb, 
    0x3db24ec0, 0xbdab9bc9, 0x3d2f3823, 0xbd4798ea, 0x3ddd6f52, 0x3c90bd0a, 0x3d0cb314, 0x3daf4566, 
    0xbd4aa7f9, 0x3dac0dd5, 0xbce52817, 0xbd2c1d35, 0x3d47cd3f, 0xbc7f90c3, 0x3d7a9527, 0xbe3e5d4e, 
    0xbd627208, 0x3d35fd52, 0x3cb3a8e2, 0xbd3bcb5e, 0xbdaef1b9, 0xbcf12efb, 0xbd87cc74, 0xbde10935, 
    0xbd5810f3, 0xbd98c38c, 0xbce8200e, 0x3cb21882, 0x3c79f534, 0x3bac40e7, 0xbd982906, 0x3d283fc5, 
    0xbcb09ae2, 0x3b9682d5, 0x3d8b19e2, 0x3d3bc74b, 0xbdbfc23f, 0x3d220d8e, 0xbd590f16, 0xbd9c629e, 
    0x3c1996f8, 0x3d7ca778, 0x3cc9bb76, 0xbdae82e2, 0xbd1e8b86, 0xbd3175fc, 0x3cc46ffd, 0x3bc707e2, 
    0xbda27916, 0x3cbc1604, 0xbbd6c6ad, 0xbd5bf250, 0xbd8569ad, 0x3ca83484, 0xbc88b458, 0xbd809bb1, 
    0xbd0598b3, 0x3ce3d93d, 0x3cc30118, 0xbd230b94, 0x3d8f3859, 0x3bf11fa9, 0xbdc9f094, 0x3dc48f2e, 
    0xbcabf06d, 0x3c3b41a7, 0x3d756321, 0x3c05f7ad, 0xbe3408b7, 0xbd171fbf, 0xbd475c60, 0xbb5666b0, 
    0x3cbea214, 0x3c69c210, 0x3cb9df52, 0xbde6804a, 0xbd65096f, 0xbd1e2e06, 0xbd0c625b, 0xbdaa2348, 
    0xbd7644d3, 0x3d2767f3, 0xbc63385b, 0xbdb7038a, 0xbd9b78cc, 0x3ceb8f66, 0xbcdd8d3a, 0xbcfd236c, 
    0x3b3cc335, 0xbdb294ef, 0x3cccb990, 0xbcb5601f, 0x3c225817, 0x3d28277c, 0xbd43188b, 0x3dbff15c, 
    0x3cdf29a4, 0x3d12a483, 0xbb6f65b6, 0xba45eedf, 0xbd140a52, 0xbcb2e515, 0x3cf1022b, 0x3d0d879b, 
    0x3cbc1fc9, 0x3c89ce0f, 0xbc3a5c78, 0xbd8dae01, 0xbc849e22, 0xbd1f3bad, 0xbd8bc570, 0xbda7eb8b, 
    0x3c27bbe8, 0xbd28831b, 0xbd51200b, 0xbd096484, 0xbc8c3b60, 0xbc9f76e1, 0x3da05464, 0xbdc3704f, 
    0x3dad7895, 0x3de05347, 0x3d279528, 0x3d50f8c3, 0x3cc16c32, 0xbca994b2, 0x3d388fd3, 0xbd895cb0, 
    0xbc4411e2, 0x3cc22bc8, 0x3c4e9a35, 0x3c8d0204, 0x3deec571, 0x3ddcae44, 0x3e04e34d, 0xbd240674, 
    0xbdb6785e, 0xbd331f44, 0x3b60db68, 0x3d4f09f9, 0xbd6a47af, 0xbd0149ff, 0xbae874fd, 0xbbbc64d5, 
    0xbb90b147, 0x3dbe3bb8, 0xbcab3842, 0x3ce66971, 0x3d92bc36, 0xbd320a62, 0x3e0df72c, 0xbdb3a93c, 
    0x3d8003c0, 0x3d916908, 0x3d3dd798, 0x3d14893b, 0x3cd528ec, 0x3d2ff4d8, 0x3d8d1e33, 0xbde9ed68, 
    0xbbb1242d, 0xbd847c02, 0x3d65d4a4, 0xbdf7ff57, 0x3e0744ee, 0x3caaf343, 0x3d786b15, 0xbc184607, 
    0xbdcbe7a2, 0xbcb5e0f1, 0xbc992dcf, 0xbc1cd2e6, 0xbd07e896, 0x3e026a1b, 0xbd22b7e9, 0xbcddc258, 
    0x3c8b1719, 0x3de347c4, 0xbd42b073, 0x3e0f1a21, 0x3dc1471b, 0xbd995095, 0x3d8fbade, 0x3dc26f00, 
    0xbd5c95c9, 0xbb35cd48, 0xbcd56087, 0xbd169898, 0x3d209f0d, 0x3dc58c40, 0xbb1d3d43, 0xbc2d89f6, 
    0xbdaaa2cb, 0xbb78fc03, 0x3db8d0de, 0xbe4a3174, 0xbc1c444f, 0xbde3e62d, 0x3d8da519, 0xbb52f0e3, 
    0xbda85330, 0xbd34fcf6, 0xbd3a977c, 0xbd300afa, 0xbd15779b, 0x3e01980e, 0x3ae4737e, 0xbd6a1821, 
    0x3c4c799f, 0x3cde882a, 0x3bc4bd0c, 0xbd002985, 0xbdb4284b, 0x3c991cbb, 0xbcc4fd17, 0x3ce59c35, 
    0xbde3fe41, 0xbce9b323, 0xbd7d11d0, 0x3d03aaef, 0xbe1a35c9, 0x3d80d0f4, 0x3bc6ed5e, 0xbc9f2d29, 
    0xbd735f54, 0xbd36c7bf, 0xbd2ca43b, 0x3d035989, 0xbdd292d0, 0x3cb5db47, 0x3c03f89c, 0xbd86750c, 
    0xbca5601b, 0x3ca8b677, 0xbd9b0a07, 0x3c1e4578, 0x3bc15572, 0x3dd227ec, 0xbd8fcfa2, 0xbd8a1aff, 
    0xbb00282e, 0x3c75f432, 0x3d57fcba, 0x3d810232, 0xbd9687b3, 0xbc72f8b7, 0xbcf78515, 0x3d0976ae, 
    0xbdca0ba8, 0xbb511d14, 0xbd8ced55, 0x3c1bea7b, 0xbd815016, 0x3db8e543, 0xbda902db, 0xbc2c7ac8, 
    0xbdf9db81, 0xbd25283d, 0xbd7b7b64, 0xbd0c1b89, 0xbd3b7ee0, 0x3d0f9d1c, 0x3c9d167c, 0xbd735d5e, 
    0xbd08bb54, 0xbe32103a, 0xbdc7868b, 0x3d947e44, 0x3d42572c, 0x3d4d1ea5, 0xbcd2566f, 0xbd0d0637, 
    0xbd951184, 0x3b447d2c, 0xbd46d198, 0x3bf660b3, 0xbd447c2b, 0xbdefd5fd, 0x3ccaf4ba, 0x3ce84e14, 
    0xbe37706d, 0x3daf4562, 0xbdb54b55, 0xbda4554a, 0xbde37213, 0xbc6085a0, 0xbe177420, 0x3d0a247c, 
    0x3d4c4745, 0xbdd93b42, 0xbc08fa0a, 0xbd2cfc2d, 0x3d518a5b, 0xbc6c4f59, 0x3c9f69e1, 0xbca1681a, 
    0xbd34ffb8, 0xbd4032f0, 0xbd61450b, 0x3bbc08e2, 0x3d5cf90a, 0x3d6766c0, 0xbbccf45f, 0xbda031e9, 
    0x3dbd0002, 0xbe8ea6e1, 0xbdf5f27d, 0x3cf80084, 0xbdf3199b, 0xbd42f8d6, 0xbe0cc7ba, 0xbc6a51fd, 
    0xbdb7077d, 0x3e36d537, 0xbdeac786, 0x3ca5e137, 0xbd3e6892, 0x3a85be12, 0x3e81d7f5, 0x3df0c3ab, 
    0xbd33e0db, 0x3d90bdc9, 0xbccdb071, 0x3d79bfaf, 0xbd1fc9b3, 0xba5978b4, 0xbd7230f6, 0x3c3fdf9f, 
    0x3d344785, 0x3e0e6575, 0xbe3bc94d, 0x3d7f86e7, 0xbdaa62fc, 0xbdf1fb22, 0xbde0572c, 0x3df29bc3, 
    0x3d1b5d4e, 0xbe15ebd1, 0x3d936f3b, 0x3dce856d, 0xbc57931e, 0x3cad9a70, 0xbdc17b31, 0xbd6615f7, 
    0xbc9b2880, 0x3e6196d1, 0x3d09cb98, 0x3d227a2b, 0xbda2ae0c, 0xbd8cd0d8, 0x3c9949b6, 0xbbbde79b, 
    0xbd2bcbe3, 0x3cea9c2b, 0x3d7863cb, 0xbdf427b6, 0xbde590d9, 0x3c7ab945, 0xbe2453f6, 0x3c34ce45, 
    0xb9b483f2, 0x3da91324, 0xbd732063, 0x3daf1986, 0x3c6ae58c, 0xbcaee5bb, 0xbde7c6ec, 0xbdb517d9, 
    0xbdde4fc0, 0xbe29af35, 0x3c0f2539, 0x3ddd3c1e, 0x3d376426, 0x3ca6e738, 0x3da866b0, 0xbd6dc9e5, 
    0x3dc5b857, 0xbc6970aa, 0x3d52051c, 0xbd3dffff, 0x3df788ac, 0x3c4640d2, 0xbdab563e, 0xbda539e5, 
    0x3d3ef58b, 0x3d95b215, 0x3cb52299, 0xbbd2c91c, 0xbd68d771, 0x3ce0f0e2, 0xbe0b7fec, 0xbd3d4036, 
    0xbd37ca30, 0xbdeca146, 0x3d857776, 0x3ce3fa42, 0xbdbaba88, 0xbe312ce4, 0xbe38d005, 0xbd14436c, 
    0x3cb34638, 0xbe417ccd, 0x3be1aa17, 0x3d8f2ff8, 0x3d8c249f, 0xbe393e35, 0x3d5e305e, 0x3d76ada0, 
    0x3c855eef, 0x3d648eba, 0xbd8c8c1a, 0x3decbf37, 0x3db30039, 0x3d59d89a, 0xbdd2202c, 0xbe094ec9, 
    0xbcbc5243, 0x3d565ce0, 0xbd872d6b, 0xbbab0357, 0x3d8e6719, 0xbd85363e, 0xbc51b8c2, 0xbdf68756, 
    0xbc9174f3, 0x3d200efb, 0xbdaaf082, 0xbe18b5ae, 0x3dd67705, 0xbcf88cb8, 0x3c9efc6d, 0x3d632979, 
    0xbc5b4e3c, 0xbd179c48, 0x3e1d5fb5, 0xbda9124b, 0xba95cac7, 0x3dd7d105, 0x3d50559a, 0xbd51de16, 
    0xbe3e3bd7, 0x3d8dc9bc, 0x3c07042f, 0x3d212e10, 0xbd1be557, 0x3d3be664, 0xbd336bce, 0xbe169932, 
    0xbd39ae67, 0x3c9a69e3, 0xbdafc0e5, 0xbd75fff5, 0x3df18de1, 0xbc39193c, 0xbd8d7580, 0xbe3e9057, 
    0x3dcbf2e8, 0x3d999335, 0xbd965541, 0xbda69844, 0x3d8fdf33, 0xbcbc5b18, 0xbdc28b88, 0xbd703995, 
    0x3a85cebe, 0x3dc6f321, 0xbd3b3737, 0xbb64e311, 0x3bd05bf1, 0x3ccfdcd5, 0x3dbbe7ad, 0xbd877aad, 
    0x3c896cac, 0xbda4a6c7, 0x3d35a04a, 0xbde85bda, 0xbd37be51, 0x3d212001, 0x3e1dc6e7, 0xbc4e9e0d, 
    0x3cba6d04, 0xbdd123af, 0xbe0a6c35, 0x3d44ab2b, 0x3c8f7ee4, 0x3c4705cc, 0xbc7393f9, 0xbd4adc11, 
    0xbca87f49, 0xbe0a703f, 0xbd7f6b2c, 0xbc71e98b, 0xbd219642, 0xbd8d7079, 0x3d1aece7, 0xbd2c4ae1, 
    0xbd26318d, 0xbdc202ef, 0x3d4bfaa1, 0xbce5e82a, 0x3d8b8197, 0x3d8724c0, 0x3d418c9c, 0x3dc57856, 
    0xbe4b037a, 0xbd714431, 0x3dd38e67, 0xbdcea148, 0xbe1eacf0, 0xbdb57c52, 0x3d0d775f, 0xbe6f42a7, 
    0xbdcd95d2, 0xbd31b526, 0x3d67ab22, 0x3d70f496, 0x3dccf048, 0x3cdd9aff, 0xbd09b2fd, 0x3ced4c13, 
    0x3d2ca911, 0xbe19ef0a, 0x3c0e28db, 0xbd6af83e, 0xbb3fd20a, 0x3c279cb1, 0xbd278c13, 0x3c0b1437, 
    0x3dff7a5e, 0xbd84a08b, 0xbcd96d8a, 0x3bd2c9ea, 0xbb39fd76, 0xbdb5fa3b, 0xbd79c0cd, 0xba73ed0c, 
    0xbe3f2598, 0xbdd0e8d6, 0x3d9760c0, 0x3c283afa, 0x3db22b6b, 0x3d8e10c4, 0x3dab985a, 0x3bba6c58, 
    0x3d0e90a3, 0xb89ef412, 0x3d8e6b5a, 0x3dd866e0, 0x3e6d2877, 0xbd1b34dd, 0xbc25403a, 0x3c52d572, 
    0xbd818500, 0xbd3705f8, 0x3dcae341, 0xbd8e2385, 0x3d2112cb, 0x3c82c918, 0x3de3ce0d, 0xbe009219, 
    0x3e1de4b4, 0xbe171d39, 0xbc881a29, 0xbe01e429, 0xbd971656, 0xbd6bfd22, 0xbe3162bd, 0x3aa19f35, 
    0xbd1a45fe, 0x3c7b1f2e, 0xbe2f9966, 0x3e72b483, 0x3de5dcbe, 0xbcffe19f, 0x3e0b57e0, 0xbe145a71, 
    0x3d1abb04, 0x3e02f37e, 0xbd794ea7, 0xbd26510d, 0x3e91862f, 0xbdd1e8fd, 0xbd41e6c5, 0x3c053722, 
    0xbd354b1f, 0x3cca3269, 0x3cc53ea1, 0xbd89f63d, 0xbe169985, 0x3d23398c, 0x3e4116a6, 0xbd957762, 
    0x3c27a065, 0x3ddc2cfe, 0xbd4e5c91, 0x3d5d61ff, 0xbdb152fa, 0xbdb2ee52, 0x3e0afd2e, 0xbdb59b99, 
    0xbe332141, 0x3c887faa, 0xbd4a6ce5, 0xbdc1c507, 0x3db51e76, 0xbc9a2856, 0x3e385658, 0x3d2848d1, 
    0x3d3512d0, 0xbe2b567b, 0x3d84dcb4, 0x3c86b2c0, 0xbd876927, 0x3d505f30, 0xbc2823b2, 0xbe4144cb, 
    0xbe70fbd3, 0xbd754226, 0x3d11b532, 0x3e4f0505, 0xbd9e7a5b, 0x3d5b72c2, 0x3dc28187, 0xbd61288b, 
    0xbdaa1cde, 0x3da6add7, 0xbd6e983d, 0x3b7e4280, 0xbc659e71, 0x3dd3ca1a, 0x3dbfb385, 0x3caa3993, 
    0xbe35ca54, 0x3b9ba97d, 0xbd9b1df7, 0xbda3bdd2, 0x3e64a713, 0xbd310464, 0x3cd09eb7, 0xbd0c479b, 
    0x3d10e7e1, 0x3d165f99, 0x3dbc628e, 0xbd769015, 0xbd22cc80, 0x3cc49558, 0x3d1b7fdc, 0x3c82bcc1, 
    0xbd9fe94e, 0xbdb51d2f, 0xbd78938e, 0xbada7280, 0x3ba6ee54, 0x3d9eafc0, 0xba5a8ac9, 0xbca90d61, 
    0xbd34b633, 0xbe4f7971, 0xb8a8d2b6, 0x3db3065a, 0x3df0b4f1, 0xbc32e388, 0xbb98f069, 0x3d9db9c8, 
    0xbcbc8ae4, 0x3e19c152, 0x3e135446, 0xbcd7d5fb, 0x3dfd4796, 0x3cb40064, 0x3d992f6b, 0x3d44250c, 
    0xbe24b0f7, 0x3d1553fb, 0xbdaaa8da, 0x3cb6a0d6, 0xbd6317ce, 0x3c837d08, 0x3d2c9d7a, 0x3e3b6d61, 
    0xbce2004b, 0x3cd19f47, 0xbe4ac302, 0xbd7bba49, 0xbca0786f, 0x3cadebcd, 0x3c177af8, 0xbce073f0, 
    0xbc88ecaa, 0x3d8428a4, 0xbde11198, 0xbd26b04c, 0x3d850aef, 0xbdc46d46, 0x3cbfead7, 0xbd0c11d2, 
    0x3dc345aa, 0x3de5d92a, 0x3dce61bf, 0x3dd5569e, 0xbc33bc58, 0x3e26f73a, 0xbdbf5ff8, 0xbdaaac12, 
    0xbdc2b35d, 0x3c7eb359, 0xbd39850c, 0xbc875057, 0x3c7fc772, 0xbdd6a3b5, 0x3d27e2cd, 0xbdfcb91e, 
    0xbdde7c31, 0x3dcf778e, 0xbc1b2ac8, 0xbd2e555a, 0x3dafc9b0, 0xbca0a01f, 0x3c93bd6c, 0xbd428f6c, 
    0xbc5ee57e, 0x3c829aea, 0xbd9d0781, 0xbdc8d1b2, 0xbc15d0e2, 0xbd1303df, 0xbc19d477, 0xbcd7de7e, 
    0xbd33d5b1, 0x3d7e21f1, 0x3d4ce878, 0x3d7d70d7, 0x3cde1958, 0x3cdee609, 0xbe08788f, 0xbcc0cd00, 
    0xbd94b987, 0xbc0a054c, 0xbe0144bd, 0xbe0c2f97, 0xbe12c8cc, 0xbd19603b, 0xbcaacbfe, 0xbdd954c4, 
    0xbddc72ea, 0x3d0c4837, 0xbbf69c88, 0xbbf2a59e, 0x3d2e780c, 0x3b7755a6, 0x3d0a9c43, 0xbd4c0fff, 
    0xbc09ce70, 0xbb920092, 0xbd7ab507, 0x3c3560a6, 0xbc81590c, 0xbda01922, 0xbdb74d26, 0xbd95b839, 
    0x3d3db25e, 0xbe162a19, 0xbd8cdf6a, 0x3db93ed4, 0xbd302abf, 0xbde0d88e, 0xbd0e43a5, 0xbdd4e743, 
    0xbc7fe333, 0xbc8fbd75, 0xbdc00123, 0xbe41917e, 0x3d8f48d7, 0xbe247ca0, 0xb839b7f3, 0x3d13f0c3, 
    0xbd80b85c, 0x3d779af6, 0xbd674f2b, 0x3c5e096c, 0x3d9b2919, 0xbb9242ac, 0x3b76f9cf, 0x3cf1e87e, 
    0xbd231372, 0xbca8cda1, 0x3c5081d7, 0xbda77cbe, 0xbd631e29, 0xbd256e32, 0x3d21da66, 0xbe295537, 
    0xbe08c3ff, 0xbda207d4, 0xbd7fa22a, 0xbc0a127e, 0xbdcc5715, 0x3d57651d, 0xbdfd2d3e, 0xbd3fb0f8, 
    0x3c3a3a49, 0x3c86e880, 0xbd2357b1, 0x3cb96d72, 0xbbd3c1e7, 0x3cdee570, 0x3bdae9ea, 0xbd63a2a3, 
    0xbdeaf409, 0x3d5b48ab, 0xbd807dc7, 0xbcdc9190, 0x3c31b54e, 0xbd5ac409, 0x3a47f81e, 0xbe36c8fc, 
    0xbd01d17a, 0x3ca416a3, 0x3cdc3071, 0xbce29cd7, 0xbd91d0fe, 0xbda05fba, 0x3c273b9a, 0xbd9b269a, 
    0xbd2f0a19, 0x3d063e0b, 0xbdb55ba1, 0xbcec24f6, 0xbd8501ce, 0x3ddcfc09, 0xbe26289a, 0xbe088a52, 
    0xbe0e2e18, 0xbd07c1ed, 0xbc691b9b, 0xbd6de098, 0xbe1b7c42, 0xbcc9fb74, 0x3cb629e7, 0xbdc44b27, 
    0xbd3ad267, 0xbc57e22e, 0x3930f3d0, 0xbc66ebd9, 0xbd03759c, 0xbd59b603, 0x3b230b8a, 0xbc0c2a1b, 
    0xbd685dba, 0xbb9f1ee7, 0xbd6672e2, 0x3ccc4729, 0x3b2dd3b1, 0xbd6324da, 0xba6a1955, 0xbd8b4aae, 
    0xbdbba581, 0xbb3a6ef2, 0xbdc48bc0, 0x3c72af02, 0xbdd1c12f, 0x3d8bb08a, 0x3c35b7bf, 0xbcf22a6f, 
    0xbd07ea0b, 0xbdca45d4, 0x3db7ad40, 0x3e2b2d2d, 0xbd9362ff, 0xbe0ba9f5, 0x3dc2c959, 0xbd9b341b, 
    0xbd9a4eaa, 0x3db7d37f, 0x3c33ef1c, 0x3d046c82, 0xbc14379e, 0xbb1a47fe, 0x3c6c1c69, 0xbd0629b6, 
    0x3dafa837, 0xbe3e008a, 0xbcc49ea4, 0x3d7546e8, 0xbc67b254, 0xbd1605a4, 0xbc99986a, 0x3cb75f1f, 
    0xbcd2de33, 0x3c0a9554, 0xbd193e70, 0xbc5e778b, 0xbd696e6a, 0xbdcbaf32, 0x3df2a759, 0x3d7ba01c, 
    0x3da72f56, 0xbd36a2e2, 0x3d6c3106, 0xbc5d7e9a, 0x3e35a549, 0xbce04303, 0xbe000037, 0x3e10aac0, 
    0xbd814bda, 0xbb96e988, 0xbcfed91a, 0xbcfa7cee, 0x3cb7e566, 0xbda98089, 0xbd896752, 0xbdc27a91, 
    0xbd03258a, 0xbc799b7b, 0xbe2d8de4, 0xbdaaada4, 0xbda06a05, 0xbb6cdc7d, 0xbe052fa7, 0x3dea6b3f, 
    0xbd285680, 0xbdcc25e6, 0xbd88c3a6, 0xbd74892b, 0xbd13ee6b, 0xbd6bd877, 0xbd8782c6, 0x3ca4b221, 
    0x3cecbc19, 0xbd1de6ce, 0x3c626f23, 0x3d3918c2, 0x3decdf80, 0x3b1da074, 0xbe2137ec, 0x3c17a742, 
    0x3c9373e4, 0xbdc44895, 0xbe2e2253, 0xbcca2f24, 0x3d25cef9, 0x3d5a37e5, 0xbd0dc5f1, 0xbc01332a, 
    0xbd154b03, 0xbc43b846, 0xbe06c367, 0xbca20fe8, 0xbd899fb5, 0xbc97e144, 0xbd9db80e, 0x3d35d187, 
    0x3ce53067, 0xbd805a5f, 0xbda65be6, 0xbca63346, 0xbd14b91d, 0xbd246cfe, 0xbe31012a, 0x3e23c8d2, 
    0x3e044169, 0x3d7e0e8b, 0x3e85d44a, 0x3d9051ff, 0xbdd9d89d, 0x3d8d4757, 0xbda7d790, 0xbcb86aae, 
    0xbddc22ae, 0x3d989877, 0xbb58c783, 0xbe065af5, 0x3dd234c1, 0xbbd12140, 0xbc8b10b1, 0x3d406caf, 
    0x3896e4e9, 0x3a0d2ded, 0xbdc6e20b, 0xbbaf4456, 0xbe02982a, 0x3bac8e1f, 0xbd657087, 0xbc9cb5df, 
    0x3d1942e7, 0xbb8dee07, 0xbd36d425, 0xbd8ef3cc, 0xbc7c0f30, 0x3c114f24, 0x3c73d42c, 0x3dadbe2a, 
    0x3c9c4ab2, 0x3d26dd72, 0xbd06b9e7, 0x3d558b90, 0xba60c5af, 0x3cce180b, 0xbc4613e2, 0xba882543, 
    0x3d31f611, 0xbe830d2b, 0xbe2a55bc, 0x3de04255, 0xbd1176ae, 0xbc4f0b11, 0xbc29c512, 0x3d3f0849, 
    0x3b739dbd, 0xbd251b75, 0xbbde2da0, 0xbcda710a, 0xbd579bf7, 0x3d305612, 0xbdd89424, 0xbd0bba3a, 
    0xbd5262f2, 0x3c9a1e6a, 0xbcec3e2b, 0xbdc32cf6, 0xbce8ed0c, 0x3d79e8dd, 0xbddb2faa, 0x3d92b70b, 
    0xbb37b727, 0xbd496862, 0x3d13c20b, 0x3c817dbc, 0xbe16b975, 0x3cc6f520, 0x3d8779cc, 0x3dc2df2a, 
    0x3c6f9b0d, 0xbe0b1d0d, 0xbda2f41b, 0xbb29793d, 0x3d84ae73, 0x3cd96230, 0xbc90aff1, 0xbbf7a2ae, 
    0xbd7271ef, 0xbbe132eb, 0x3a353736, 0x3c9afc37, 0xbdabded6, 0xbc66c625, 0xbdc35c41, 0x3b61d31d, 
    0x3d6c4ea0, 0x3c90eea1, 0xbda0332f, 0x3dabc240, 0x3c9c05f9, 0x3d80ac38, 0xbd8e2a4d, 0x3c299507, 
    0x3d03dd7f, 0xbcf7c3e7, 0x3d86d923, 0xbe83dcf5, 0x3cae291a, 0x3d1e585e, 0xbc95edc5, 0x3d44319f, 
    0xbbce4d6c, 0x3c051e86, 0xbd02fc92, 0xbd519dcb, 0xbca69509, 0xbc2d6e77, 0xbd6f1090, 0xbdac9e65, 
    0xbd7ba9a2, 0x3d2d4c90, 0xbd8ceee3, 0x3dd56d20, 0xbdcc1d36, 0xbd13aba3, 0x3d4403d9, 0xbe02d93d, 
    0x3dbdf530, 0xbe2be2d0, 0xbe030e12, 0xbd730e45, 0xbd1f4efa, 0xbd372377, 0xbd60109e, 0x3e054a43, 
    0x3c7917fc, 0xbccdd7a5, 0x3ca157e5, 0xbdf65998, 0xbc9a8f6d, 0x3c2d770c, 0x3d77f653, 0x3d9f679f, 
    0xbd40e552, 0xbdc1461d, 0xbdff53ae, 0x3dabb5f7, 0x3d68fd0e, 0xbcebf957, 0x3dbdd58d, 0xbd163b05, 
    0xbccb4272, 0xbc42d0ee, 0xbdd5631f, 0xbdaef8b4, 0xbd7be31b, 0xbe41bc44, 0xbda680ca, 0xbab37466, 
    0xbd07e45e, 0xbdc183e7, 0x3df0b768, 0xbdffe5c6, 0xbbd87889, 0xbd222df8, 0xbce45d48, 0x3e33a828, 
    0xbc91feee, 0xbd8aa90e, 0x3d807041, 0x3e8037fb, 0xbd0b84ca, 0xbe7b7fda, 0xbd5bdd8d, 0xbd031b1c, 
    0xbc9f6ede, 0xbdc4b773, 0xbcab2ef8, 0xbd43f1fd, 0x3b94d282, 0xbc0f4ef6, 0x3ce92c27, 0x3cbd9577, 
    0xbc0f99a5, 0x3d467250, 0xbe300b00, 0xbd134439, 0x3ced7e63, 0xbd8cf99c, 0xbe3545b0, 0x3e152969, 
    0xbdb6891e, 0x3c3cb43a, 0x3d5485a2, 0x3d720fec, 0x3d5e68ca, 0xbd0eac81, 0x3d89bfd7, 0x3d95630e, 
    0x3d92d108, 0x3e05040e, 0x3d4b928a, 0x3e10f43e, 0xbdd35b8c, 0x3d9d12b8, 0xbd6061ab, 0xbcbfff04, 
    0xbdd810a2, 0x3d9ecf66, 0x3cab14c1, 0xbda44787, 0x3d7c9da9, 0xbcca0337, 0xbd4e5a51, 0xbd0db280, 
    0x3c66243b, 0xbe02314b, 0x3d6841d1, 0xbd3abd7b, 0xbcf31ba8, 0xbcc79f9c, 0xbd8daf3d, 0xbdc83160, 
    0xbdfccbe7, 0x3da173cd, 0xbc74c6fa, 0xbc6b91d4, 0xbd74bb76, 0xbe060704, 0x3d8ccaec, 0xbde04361, 
    0xbd1ca7ae, 0xbe161570, 0xbd8f1996, 0x3e6c19a2, 0x3cca34a1, 0x3d31b87b, 0xbe079e43, 0xbdc844f0, 
    0xbb3955e7, 0xbe00fea2, 0x3d7e51c8, 0x3d0de9b9, 0x3dec6e22, 0xbdf86143, 0xbd8d2e89, 0x3c9627f0, 
    0xbd0868d1, 0xbb4917b0, 0xbd62b825, 0xbd7bfd46, 0xbbc19a83, 0x3c9927c3, 0xbdfa5d92, 0xbd83e30e, 
    0x3e10d2fb, 0x3d55d55f, 0xbd36ddc6, 0xbdd41ec8, 0x3d54fcb3, 0xbda8ecc5, 0x3cc79116, 0xbc808d61, 
    0xbe7f3d3f, 0xbdd59e2f, 0xbdd012a6, 0x3e35ddc8, 0x3da8ebe3, 0x3d3eddae, 0xbcfc7a66, 0xbe91ba8e, 
    0xbcec13e7, 0xbd31cf68, 0xbd0bbd98, 0x3c86c976, 0x3d056d47, 0xbded62a8, 0xbca1ffc3, 0x3cbe06c1, 
    0x3cc6c81f, 0xbd4ab94c, 0xbdddc73c, 0xbe481473, 0x3daf6a8d, 0xbd975968, 0x3e07cc03, 0xbd4a8e59, 
    0x3dbc3822, 0x3d157ea6, 0x3dd4ef0b, 0x3d3dd201, 0x3dbf0928, 0xbe46205a, 0xbe0f90f9, 0x3d841bdd, 
    0xbd056d5f, 0xbdba0696, 0xbd53bdf7, 0x3d35b863, 0x3df09299, 0x3e2a19f1, 0x3de102f0, 0xbe4f9737, 
    0xbd915527, 0xbd0406d0, 0xbd282853, 0x3d0de0ad, 0x3d916f11, 0xbc998a82, 0x3d8a534e, 0xbd27fbdf, 
    0x3dddf1f8, 0xbdc26e26, 0x3e1a0408, 0xbda74a5b, 0xbd12721a, 0xbcfaa8db, 0x3e5506a7, 0x3c4ed567, 
    0xbdebaab9, 0xbe2da378, 0x3dd10b63, 0x3d10f7a5, 0x3dacf5a9, 0x3de4cf35, 0x3dad53ae, 0x3caa99b1, 
    0x3e1b8235, 0x3cc30380, 0xbc206034, 0x3da70e4d, 0x3daa8410, 0xbde404f0, 0xbdbd380c, 0xbdae0c63, 
    0x3d237a72, 0xbdda6696, 0xbe005c4b, 0x3c8bd98e, 0xbddc5bb5, 0x3cf80af0, 0x3e324282, 0xbd93afcb, 
    0x3d867e0c, 0x3cad302f, 0xbd17131d, 0x3d8742f4, 0xbd1a6e77, 0x3d8a27c8, 0x3b657294, 0xbd488a89, 
    0xba7677ca, 0xbd2cae85, 0x3d3135be, 0xbd0eaab5, 0x3c3d7f33, 0x3e02c35d, 0x3c92f3b2, 0x3d69dda6, 
    0xbe03ecb6, 0xbd06931f, 0x3ca43abb, 0x3cd72d9b, 0xbe093e9c, 0xbd87e209, 0xbe207540, 0xbd951549, 
    0xbceb174b, 0xbd81f8b8, 0xbe62cc7c, 0x3d77aa7a, 0x3d604ce2, 0xbd010626, 0x3de450ea, 0xbdba3a76, 
    0x3c8b4074, 0x3caddf9e, 0xbcd8f132, 0x3d6a3f02, 0x3c07805f, 0x3dc4142b, 0xbe15b355, 0xbe843e7a, 
    0xbdb3f6be, 0xbde35640, 0x3d6e3fbf, 0xbdccb8a2, 0xbe000c13, 0x3e821ecf, 0xbd6a4e99, 0x3e3bed30, 
    0x3e07360d, 0xbd85c1ca, 0xbc9091c5, 0xbc869c26, 0xbe80dd94, 0x3d3d97e9, 0x3c7e482f, 0x3d437a02, 
    0x3a1fe3a4, 0x3dae4c1a, 0xbd55b1f8, 0x3db54a65, 0x3d83b096, 0xbd2ef7f4, 0xbc4a093c, 0xbd796b9d, 
    0x3d6bbc0a, 0x3d0990c4, 0xbd9427b0, 0x3b4115e7, 0xbd3843e1, 0xbc8c9c71, 0xbdf5acf5, 0xbe319e6a, 
    0x3d1575e6, 0x3da103af, 0xbdc7d786, 0x3ddaf72e, 0xbd19befd, 0x3d6de5ec, 0x3e0a8164, 0xbd4955bd, 
    0xbc6d5171, 0xbbf29f6d, 0xbda1b9c8, 0x3d6f58a5, 0x3cb39977, 0x3d3d3ce0, 0xbd4a0839, 0xbbdeada0, 
    0xbdc9528f, 0xbaec7647, 0xbdb126aa, 0x3d6fe0f3, 0x3d2757b6, 0xbda1e585, 0x3d8cca1f, 0xbdaff33a, 
    0x3d38d4fd, 0x3d7e68de, 0xbd09ae34, 0x3dd3011e, 0x3c31e4f1, 0xbbf30d0a, 0xbde36e87, 0xbd2a9a36, 
    0xbdc2d490, 0x3d9c2f25, 0xbcc337e0, 0x3db07999, 0xbc65bded, 0x3da44d23, 0x3de30081, 0x3d332737, 
    0xbd59aeac, 0xbdafeef1, 0xbd5f9895, 0x3c1ffd4e, 0xbd5361ee, 0xbd0dfbe3, 0xbcbfd583, 0x3e143050, 
    0xbd4b3c4d, 0xbd1300be, 0xbdfe1100, 0x3d29621a, 0x3d870dab, 0xbdc9e481, 0x3d9b7b71, 0xbd483aea, 
    0x3d57406a, 0x3da77f58, 0xbd82850f, 0x3db790fe, 0x3d7594eb, 0x3dcff6a0, 0xbd1997a6, 0xbd2fa171, 
    0x3d209b53, 0xbd7cbeb5, 0xbcc3b4e4, 0xbcf04941, 0x3da28a07, 0xbce10009, 0x3dc57787, 0xbc0692ed, 
    0x3daa7a88, 0x3c33ca11, 0x3d3b85e8, 0xbe0c2fcf, 0x3dcbbf14, 0x3d81c229, 0xbe0ec031, 0x3c67ec63, 
    0xbd8d903b, 0xbd02f456, 0x3d2f8180, 0xbdf192fc, 0x3c22df63, 0xbdaa1816, 0x3cd5ea67, 0xbdf8efc0, 
    0xbcbd311d, 0xbd4f73e2, 0x3d4a2586, 0x3dd2ab9a, 0x3d9df110, 0xbc602dc7, 0x3d3cb7f3, 0x3e00ae8f, 
    0x3c0930db, 0x3d222d7d, 0x3c8bb766, 0xbd7ede70, 0x3da1d1cc, 0xbd346682, 0x3ddbfe75, 0x3df32fa0, 
    0x3d910c23, 0x3d813f6c, 0x3d5eedc3, 0x3de7f199, 0x3cbdf778, 0x3c2a1a79, 0xbd60534f, 0xbb3ed68e, 
    0xbceae05d, 0x3d875840, 0xbc04d7cc, 0xbd5aa820, 0xbd430c4b, 0xbccb4009, 0xbd30d9d9, 0xbda929d0, 
    0xbd8a4517, 0xbd5d4b1a, 0x3cef4e40, 0xbd72fceb, 0xbc0648a9, 0xbcf894ef, 0x3df2ad84, 0x3d421ff0, 
    0x3c690fe5, 0x3ca5659d, 0x3cd7725a, 0xbdc81575, 0xbdc7bc72, 0x3e106d21, 0x3e685194, 0xbc521f73, 
    0x3c690331, 0x3cf88d3a, 0x3ca1ed99, 0xbd55ae25, 0x3d6768d2, 0xbd77fb24, 0xbd548f05, 0xbba489a2, 
    0x3ce4790e, 0x3cafdc71, 0xbd1a2f3a, 0x3af91a35, 0xbc4c58f7, 0xbd1fae25, 0xbd86aebc, 0xbb8ecdc5, 
    0xbdbbd5a8, 0x3c1fc8b8, 0xbd1f6c73, 0xbe4a9fa1, 0xbe31d24d, 0x3d2f81f3, 0x3d7dd061, 0xbdb6c876, 
    0xbe336ad2, 0xbc9b97d7, 0x3d92f68a, 0xbde3a15c, 0xbce1ed7f, 0x3e0de445, 0xbdf6daa3, 0xbe0fd566, 
    0xbdf5435b, 0xbd0842dd, 0x3ca0d7e7, 0x3c708726, 0xbe2d330e, 0xbd0a9886, 0x3d0a49e3, 0xbe465cec, 
    0x3d6a3c56, 0xbc23a5e4, 0x3d6b7688, 0x3d95d303, 0x3b31890f, 0xbda53dbe, 0x3d4990c2, 0x3c564479, 
    0x3dc75f4e, 0x3daa2eec, 0xbdb0d06a, 0xbd3d0d3c, 0xbdfb26c8, 0xbd43b2e0, 0x3e00ec10, 0xbcd7a930, 
    0xbd941ff7, 0x3d8e0a17, 0xbdb2d944, 0x3d860983, 0x3d988aee, 0xbd3c0110, 0xbdf10052, 0x3b9c76e5, 
    0xbc83e704, 0x3c58feaf, 0xbd048fbd, 0x3bf7820a, 0xbcafb267, 0x3d419cb5, 0xbd552b27, 0x3cf95260, 
    0xbe0a7597, 0x3d698930, 0x3d5723de, 0xbcecc889, 0x3d47dbae, 0x3c9accba, 0xbc256dd7, 0xbd2e8ff9, 
    0x3d4c8d46, 0x3e00afba, 0xbdbeb671, 0x3dadfb71, 0xbd347f1a, 0x3d0bf4a3, 0xbe033981, 0x3e064afb, 
    0x3c79d755, 0x3dca80cd, 0xbdb916a2, 0x398b1d95, 0x3da8778d, 0x3d26f74f, 0xbd969593, 0xbd9cff69, 
    0xbb83b6de, 0x3e1859ca, 0x3c088f52, 0x3d38bc3e, 0x3ddbedc7, 0x3d7fad6f, 0xbd7f4444, 0x3d2556c5, 
    0xbc759dcb, 0xbd312d16, 0xbd2c487c, 0xbe1e15d6, 0xbcf87e86, 0x3d444daf, 0xbc0e1809, 0xbd33c294, 
    0x3d5dd461, 0x3e0b238a, 0x3e19a522, 0x3dbabe6e, 0x3e10c6e3, 0x3dc9af52, 0x3bc3e5e9, 0x3e44231b, 
    0x3dd9a838, 0x3de8a12b, 0xbd770250, 0x3d3c8e51, 0x3d998628, 0xbd0ca5a0, 0xbdf4a3c3, 0xbd6a8341, 
    0xbcb2c5c8, 0x3e5364cb, 0x3b83050c, 0x3e153f2a, 0x3e109702, 0x3e264d43, 0x3c601bef, 0x3d4ae1e6, 
    0x3d4717be, 0xbc09854a, 0x3d03a0b4, 0x3c386956, 0xbdcd6e58, 0x3c0d787b, 0x3cec6f6e, 0x3d1c0e01, 
    0xbe411539, 0x3dfb287b, 0x3b365a93, 0x3bf1f57f, 0xbd811ebd, 0xbd726497, 0xbcd3afd9, 0xbda7bbc9, 
    0xbdade3b5, 0xbe30d434, 0xbd607ce4, 0xba098fdd, 0xbd014f4f, 0xbded3494, 0xbc81801d, 0xbd728cf8, 
    0xbc836bab, 0xbd4a33c6, 0x3cb43dc0, 0x3bc98169, 0xbdc0bc8a, 0xbd5c21f3, 0x3d4b52fb, 0xbbfd611d, 
    0x3c058b1a, 0xbdd2374d, 0x3c0fec0c, 0x3cfdb013, 0xbd6a5690, 0x3d883bb9, 0x3c755685, 0xbcf2f213, 
    0xbd652bc5, 0x3dd84402, 0x3c5da7cc, 0xbac20b16, 0xbdfc1abc, 0x3cfeb482, 0x39d72196, 0xbdb3f49f, 
    0xbe522aef, 0xbdc23118, 0xbb6a58b1, 0xbe00f8fe, 0x3d393e84, 0xbc1fa5c5, 0xbddb1c2d, 0x3ce9dbbb, 
    0xbc66ba02, 0xba59de97, 0x3d30e700, 0x3d220724, 0xbe30933d, 0xb84ba30c, 0x3d3917c0, 0xba92d5f7, 
    0x3c154627, 0xbd4075d4, 0x3c0e3a0d, 0x3d430063, 0x3c7b86d5, 0x3d6f5a7b, 0x3ab8c37c, 0xbd0466f2, 
    0xbc9b151b, 0x3c235dc4, 0x3c2f78c2, 0xbcd27f23, 0xbda1eb65, 0x3bac9b07, 0x3de2ab03, 0xbde88b00, 
    0xbda3af54, 0xbd94a7e3, 0x3cde9708, 0xbd9a108c, 0xbd5b2a86, 0xbcbd0071, 0xbc2f8de1, 0xb9ec5fb3, 
    0x3c1e4000, 0xbc57bfc6, 0x3d0f4282, 0x3db1f692, 0xbdc8c76b, 0x3bedb6cd, 0x3c80ccd9, 0x3c37a54f, 
    0xb7d0ddb9, 0x3d32017d, 0xbced700e, 0x3d43f862, 0xbce49f98, 0x3c09a4fb, 0xbcb12648, 0xbd83aea1, 
    0xbb910b34, 0x3c029c47, 0xbde72de0, 0x3d8f9206, 0x3d38dd12, 0x3cac6035, 0x3d31d1be, 0xbdb4ff38, 
    0x3d9e26cd, 0xbd3ae39f, 0xbd6b942a, 0xbd978132, 0xbe205361, 0x3cd68ff9, 0xbe08c216, 0xbe087baa, 
    0x3dbf5a3b, 0xbe2fbccd, 0xbd138485, 0x3e0e4611, 0xbdfb263b, 0xbde67c4d, 0x3df8554f, 0xbd3fe8a1, 
    0xbe0d572b, 0xbe339517, 0x3b16ec0d, 0xbd4a6a29, 0xbd2315f2, 0xbd3e085a, 0xbcec1705, 0xbd96d3b1, 
    0x3b8c80dc, 0xbdaf30da, 0xbe17d5aa, 0xbd327139, 0x3d3fa16c, 0xbd801071, 0x3d828089, 0xbd25d68e, 
    0x3de77642, 0xba8b0cb4, 0xbc5f3bd1, 0xbd5cfa6a, 0x3d91ffd9, 0xbe01e830, 0xbe19f07c, 0xbe742a9c, 
    0x3e0de2bd, 0xbcc2e77b, 0x3df1a532, 0x3ddc00da, 0xbe76d483, 0xbde4f1df, 0x3d10fa0e, 0xbdccbf9a, 
    0xbd85a9c4, 0xbdced871, 0xbae732cb, 0xbd93f7ea, 0xbdb28cec, 0x3d413d81, 0xbddb6a71, 0x3cf4f03a, 
    0x3ccf4ac3, 0xbddc92c0, 0xbd839586, 0xbdec61f3, 0x3c99794a, 0x3d54969a, 0x3e072da9, 0xbd53266f, 
    0xbd135f5d, 0xbd12bcde, 0x3e1bd224, 0xbc621eb0, 0x3d48ca78, 0x3dc2f366, 0xbe0300fe, 0xbdb9590b, 
    0x3e063f13, 0x3dbebcc6, 0x3a2268ed, 0xbcbb0d08, 0xbe3f28ad, 0xbd586392, 0x3d34af97, 0xbe37e9d9, 
    0x3d62085d, 0xbd8a1973, 0x3de70c61, 0xbd85f14f, 0xbd10b701, 0x3d4e788a, 0x3d3f0b69, 0x3ccd28c3
};

static const uint32_t _k31[] = {
    0xbf7fa668, 0xbe803f96, 0xbe322428, 0xbeb02b2d, 0xbf3d8486, 0x3cd6a820, 0x3ec37ca4, 0xbfe221b8, 
    0xbeb20fc1, 0x3f4ea3c8, 0x3e205db4, 0x3ee47550, 0x3e8e589a, 0x3ebf062e, 0xbf33f0fa, 0x3f4e9d24, 
    0x3e8f9eab, 0xbb812c80, 0xbf9d7448, 0xbeb1c473, 0x3f23c46d, 0x3f6eb4d0, 0x3f16b6fc, 0x3f33c78d, 
    0x3f55d716, 0x3ee43972, 0xbeb6dc22, 0xbd47f978, 0xbec3cad8, 0xc00b25fa, 0x3f1684c5, 0x3f1a8e56
};

static const uint32_t _k37[] = {
    0x3d0bd8af, 0x3c92bec9, 0x3f69bce9, 0xbf54eeb0, 0xbf436d0a, 0x3ebe6bdc, 0x3f14080d, 0xbe1b4f2d, 
    0x3e2d4f17, 0x3e813232, 0xbf180f1d, 0x3f1d542b, 0xbf1358d3, 0x3dc77b0e, 0xbc847fb7, 0x3d11569e, 
    0x3e117cd2, 0x3f39da4c, 0xbf5727be, 0xbf9a6137, 0xbeb67421, 0x3eafd3c3, 0xbf72729b, 0x3e7eb79a, 
    0xbec26b87, 0x3e375380, 0xbee750c7, 0x3f187b97, 0xbd5c810a, 0xbfb59bf8, 0xbe8ca23c, 0xbeefd695, 
    0x3e785032, 0x3d87942e, 0xbcb493f7, 0xbf51e572, 0x3f026aeb, 0xbd90e4fc, 0x3f53c7d4, 0x3e3ab874, 
    0xbcd54c0e, 0xbf3123b1, 0x3e109af9, 0xbfc63e23, 0xbf002cf8, 0xbeebf23e, 0xbf20f6f0, 0xbf5aeeec, 
    0xbf0b83de, 0xbea5e003, 0xbe9ecdf4, 0xbf065302, 0xbea4ac50, 0x3e0b892f, 0xbf23fe06, 0xbf15ba21, 
    0x3e6d5b36, 0x3e29857f, 0xbf8a4549, 0xbde47f9b, 0xbf2250d1, 0x3dfa4473, 0xbfacb848, 0x3f9e8847, 
    0x3e4c7414, 0xbeb8fd5e, 0xc0091596, 0xbf8c0070, 0x3e4ef40c, 0xbf8bfdbb, 0xbf4862bc, 0x3f116c41, 
    0xbeb3ae88, 0x3d0e09af, 0x3f2c4a3f, 0x3d8db646, 0x3edc4a1d, 0x3bbd92fe, 0xbe80cde9, 0xbf980ab4, 
    0xbf69a409, 0xbe82a62a, 0xbdf80056, 0xbdc8fe54, 0x3f225db6, 0xbf92b426, 0xbf50c1f4, 0xbf22248b, 
    0xbe90ca7e, 0x3dbfc3b2, 0xbf1398c7, 0xbf837795, 0xbd584db7, 0xbf42a01c, 0xbffa3f02, 0x3ec12d3d, 
    0xbe7d2e8c, 0x3e969645, 0xbe5aeb92, 0x3e9aeb0b, 0xbf6e3890, 0xbfc04294, 0xbf430617, 0xbebded45, 
    0x3dd2a5d6, 0x3f320ef5, 0xbd78112e, 0xbe3c9f24, 0x3e274dfb, 0xbd46568a, 0x3f5e8a15, 0xbcbbc272, 
    0xbdb9f564, 0x3e6991e5, 0xbf5c0e30, 0x3e51237a, 0xbf2b6580, 0x3e679658, 0x3f92cfc3, 0x3eaff417, 
    0x3f7c7822, 0xbf0630b2, 0xbc3ec4c4, 0xbe3fdef0, 0x3dd99b48, 0xbe53223a, 0x3ea69c8a, 0x3f04d03c, 
    0xbeb4431e, 0x3c9e104d, 0xbf26324d, 0xbe218de0, 0xbef96015, 0xbe817d16, 0x3ecfbc63, 0xbe1eb779, 
    0x3ee98b12, 0x3dae53c7, 0x3e950f56, 0xbe95fde6, 0xbecb2a19, 0xbe0b773c, 0xbe25cebb, 0xbe6fd42d, 
    0xbe24cac0, 0xbe8fc3ec, 0x3eb11bca, 0x3e923702, 0xbe4d0704, 0xbe13d4fa, 0x3e2e16d3, 0x3e45f71c, 
    0xbde1d441, 0xbe48a35a, 0x3e6104c4, 0xbebe931b, 0x3ecc5a45, 0xbed2a3a5, 0x3e281a58, 0x3ecab751, 
    0xbf10b8c5, 0x3f95381a, 0xbe36a6fb, 0xbf02e289, 0xbf8d94bf, 0x3f18fd18, 0x3d454129, 0x3dea151e, 
    0xbd600968, 0x3f84cf67, 0x3ebf658e, 0x3ea83a19, 0x3bdec4c4, 0xbe2a0214, 0xbd344308, 0xbde63eb6, 
    0x3ec0cb57, 0x3f193eac, 0xbe9d0db3, 0xbee1fb54, 0xbdd199da, 0xbcbbc42d, 0xbdd266fc, 0xbee8f6bd, 
    0xbe652828, 0xbea2f2c5, 0x3da8cd12, 0xbe52c61f, 0x3e1d6448, 0xbef143e9, 0xbe6bd98f, 0x3e8feb4e, 
    0xbe9ba729, 0xbed5e5e2, 0xbf8657f9, 0xbf1190e0, 0xbe64c0e6, 0x3e91f756, 0xbd014441, 0xbed1af89, 
    0xbd4bb4ff, 0x3eb82978, 0xbf17728f, 0x3ed045df, 0xbcb65ae3, 0xbc63df26, 0x3e4ec18e, 0xbedcdbf8, 
    0xbef3ce1f, 0x3f0aca7c, 0x3f27e85c, 0xbe17f5b3, 0x3aa99c0e, 0xbf933a98, 0xbedee3fd, 0xbedb1e09, 
    0xbf5581f7, 0x3eeaa907, 0x3ef636c2, 0xbb7184db, 0xbeca2abd, 0x3f275f6f, 0x3f157b4c, 0xbf3c0cfa, 
    0x3e3aa013, 0x3da7c474, 0xbe18bc92, 0x3f6fce25, 0xbf0894fc, 0xbf67bd92, 0x3ee8388b, 0xbe047bad, 
    0x3d872c5c, 0x3a62f35c, 0xbe3fc07b, 0x3ea7cd41, 0xbcaf1513, 0xbec15964, 0x3f4ba6fc, 0x3eb42a60, 
    0xbf0e0fe4, 0xbf336537, 0xbe60218b, 0x3eb0e98e, 0xbf10df50, 0xbf4f0df5, 0x3ee9935c, 0x3e3d22dc, 
    0xbdcae030, 0xbe78b892, 0x3e12c82d, 0xbe63b9fc, 0x3ca48b5d, 0x3f64bce3, 0xbd8dc4d7, 0xbf56d7a8, 
    0x3edf4d1b, 0xbf3212f6, 0xbe4bc0b7, 0x3f2f096f, 0x3e1ba443, 0xbec54ad4, 0xbd9137a8, 0x3e961838, 
    0xbf8180c1, 0xbf045c34, 0x3d96411f, 0xbe24fcd4, 0x3efc9aa3, 0xbd98aef5, 0x3ea73bb1, 0x3eaa135f, 
    0xbf1c25e6, 0xbe34eed8, 0x3e8dfeba, 0x3ccd99ee, 0xbde89cbe, 0x3e2cee40, 0x3d5cb847, 0xbe1f89d6, 
    0x3f544c37, 0x3d2a1149, 0xbf18635e, 0xbe879982, 0x3f18d175, 0xbe80c906, 0x3ebfcad5, 0x3dccd4d2, 
    0x3f119618, 0xbf381bd8, 0x3e9e5b05, 0xbe4cb38c, 0xbe18e34b, 0x3e728779, 0xbea97f20, 0x3f50b9ae, 
    0x3f3329c2, 0x3f10fd51, 0x3ea6af2b, 0x3ee871d4, 0xbd46102c, 0x3e2845a8, 0xbe02c95e, 0xbe920629, 
    0x3ec94ef6, 0x3e8bc7e2, 0xbe2b3ca9, 0xbf00ff64, 0xbdac7bf3, 0xbe2af567, 0x3f59e8e9, 0x3f261606, 
    0xbe3d11e9, 0x3d2bf365, 0x3ee068b0, 0xbe40c332, 0x3e4f8cc8, 0xbe1ce13f, 0xbe362ee0, 0x3dd75be7, 
    0x3f0153c4, 0xbe36fed9, 0x3eb16563, 0xbd6c088e, 0xbf0d971a, 0xbe991c5d, 0xbf2040d2, 0x3f167b4a, 
    0xbd64cea2, 0xbe86f38a, 0xbede239c, 0x3f278fee, 0x3f012df3, 0x3f019263, 0xbe2a88e6, 0x3e7467f6, 
    0x3ef28e02, 0xbe692156, 0xbf854499, 0xbfdab0b2, 0xbcc6f10c, 0x3e02d6b6, 0x3e528310, 0xbce13807, 
    0x3e76e3a6, 0xbe9a6e08, 0x3d494c2b, 0xbe4bfde1, 0xbeddd22a, 0xbf780c5d, 0x3dfa9ce6, 0xbcdf45f3, 
    0x3d80ca6a, 0xbfa5482a, 0xbea5a3d9, 0xbf3bcc27, 0xbf4e7e10, 0xbed0c43b, 0x3e1cc507, 0x3e8cf50f, 
    0x3e7ddac4, 0x3e8bdfd8, 0x3f195e72, 0x3eab5543, 0x3e3d75f7, 0x3edb2216, 0x3e00fe4f, 0x3e27de6d, 
    0x3e44616d, 0xbf625b49, 0xbf91d57a, 0xbee32410, 0x3db914ff, 0x3ea38304, 0xbea8f704, 0x3e5f008d, 
    0xbe083b46, 0xbf167a5a, 0x3e216560, 0xbf2e0a89, 0xbbda51be, 0xbfc70974, 0x3f01aeaa, 0x3c251cdc, 
    0x3f1428da, 0xbde06c56, 0x3ebf3ec7, 0x3ec2d051, 0xbed9ff46, 0x3f79d9a0, 0x3d871dc9, 0xbe6dd04b, 
    0xbf0b6492, 0xbe8827e6, 0xbece9e80, 0x3ed3863a, 0x3ec8cc6f, 0xbca46ba3, 0x3e715660, 0xbe9fbafc, 
    0x3ebd7be4, 0xbf009825, 0xbe8d98ff, 0x3e0ba27c, 0xbd716a99, 0xbea28241, 0x3edf1d25, 0xbda30b4b, 
    0xbbcd58d1, 0x3e981cc4, 0xbde45013, 0x3ef40661, 0xbf3fdd1a, 0xbf50c888, 0x3dce1511, 0xbe50ee93, 
    0x3ef2cb90, 0x3dae65a8, 0x3e911b92, 0xbc477468, 0xbe813226, 0x3f6420e4, 0xbe11811a, 0xbf27ad20, 
    0x3e83da1e, 0xbe3b3867, 0xbec4500c, 0xbf0b839a, 0xbf20b80b, 0xbe9e68f3, 0x3f347180, 0xbeba6ec7, 
    0xbeeec322, 0x3c88a0a0, 0xbe6e7014, 0x3eb5a3ba, 0xbead3ff7, 0xbd8dd3c0, 0x3cfdc57c, 0xbeb55143, 
    0x3e153528, 0x3f08ceee, 0x3e41873d, 0xbe82de89, 0xbef80afe, 0xbf2231af, 0x3e572396, 0x3ed20ba5, 
    0x3e39e316, 0xbe9529a7, 0xbc821bc9, 0x3e64126f, 0x3ded03af, 0xbdcf8753, 0x3e04d96c, 0xbf0ff471, 
    0x3f4d4b25, 0x3e1dcffa, 0xbe3c11c5, 0x3e36c486, 0x3dfc6aa1, 0x3e36c85f, 0x3e98e045, 0x3e7c52fc, 
    0xbeed163a, 0xbe7d5b14, 0x3e0a409b, 0x3ec75cc3, 0xbf025c8c, 0x3eb01f0c, 0xbf28b584, 0x3ea4e893, 
    0xbeb72cf4, 0x3f1a4d60, 0x3e9b9ada, 0xbe9aa5f9, 0xbf301de6, 0xbe975b0e, 0x3edf3e5a, 0x3f09e958, 
    0x3ef2120a, 0xbea3d603, 0xbf42ec87, 0xbeec6449, 0x3e8baef5, 0xbe8afb86, 0x3ec7c30a, 0xbf3f8ccb, 
    0xbde2e501, 0x3ed4569b, 0x3f3ef26f, 0x3edee92d, 0x3e961c71, 0x3f10f7f2, 0x3e12d1aa, 0xbe4e578a, 
    0xbe4b01bc, 0xbeb1d07a, 0xbd958121, 0x3e6deba3, 0xbf57236c, 0xbd7936eb, 0x3ecc59ce, 0xbd4144c7, 
    0xbe14f3a1, 0xbe0283aa, 0xbd48a6f3, 0xbf6ee914, 0x3ee41ea2, 0x3dfe54f0, 0x3ed1dc8b, 0x3daa2ec2, 
    0x3f0b3a6c, 0xbf0a4bc4, 0xbf25c498, 0xbef50b3c, 0x3eb2a4ca, 0x3e2318fe, 0x3dd0fa6d, 0xbd2df31f, 
    0xbf58e113, 0x3bfa5696, 0xbd1ffca9, 0xbe6a0edc, 0x3ea244dd, 0x3eea3c98, 0xbf053c5f, 0x3d210bdc, 
    0xbfa53c23, 0xbe5650bb, 0x3e9b8590, 0xbfa986e8, 0x3e0dd7c3, 0x3f30f32c, 0xbea78955, 0xbdf91775, 
    0xbef9cdd5, 0xbf0b5524, 0xbe4532cb, 0xbf01e8d4, 0xbf02d14c, 0x3d978d80, 0x3ed2ea7d, 0xbf0b6633, 
    0x3ece9de8, 0xbe9a5732, 0xbde145bd, 0xbf9dfe05, 0x3e995419, 0x3def1875, 0x3e56588d, 0x3eac1786, 
    0xbe2dfd9f, 0xbf2f54b2, 0x3d32265c, 0xbf1a4fee, 0x3d118c6c, 0xbe5190cc, 0xbf00cbcd, 0x3f072144, 
    0xbf35e012, 0xbf3fc7ff, 0x3edacb59, 0xbec75d79, 0x3f109e12, 0x3f1ec819, 0xbf5e67a7, 0xbe996468, 
    0xbe9dabe4, 0x3e292bf6, 0xbf042267, 0x3ec3fb85, 0xbf58058e, 0xbe93e7c6, 0x3ee3b80f, 0xbf1c6512, 
    0x3e7af5d3, 0xbe127e49, 0xbddfaf82, 0xbf2fd807, 0xbbd8e6b6, 0x3ebb18a0, 0xbf096e5d, 0x3eac3c5e, 
    0xbe7fa0f6, 0x3e961cc9, 0xbdc81ba7, 0xbef6501a, 0x3ebea428, 0x3dc1a49e, 0xbf62661b, 0xbf11867b, 
    0xbef1d480, 0x3e9ed570, 0x3e8cdbd4, 0xbec9b859, 0x3ed70620, 0x3cb837a0, 0xbf8d7919, 0xbff7b388, 
    0xbf0d1a36, 0xbf89fd67, 0x3e8a11cb, 0xbb9ca6f8, 0xbe071648, 0xbef402aa, 0xbea86a38, 0xbea913a3, 
    0x3e676728, 0x3ef384ec, 0xbef70f76, 0x3ebebf3f, 0xbca6b889, 0x3ea2776e, 0xbf7a0aa5, 0x3ef2bc33, 
    0x3f073471, 0x3ea38fb7, 0xbee167c8, 0xbd271db5, 0x3f00b495, 0xbd4bab74, 0x3db916a9, 0xbe68d351, 
    0x3e055037, 0x3e9033de, 0x3e81fb76, 0xbe3ba2d0, 0x3e931057, 0xbdf3beab, 0xbe46fb58, 0xbe688cf4, 
    0xbe4ffe02, 0xbed110f0, 0x3ec3e09d, 0x3ed24cd9, 0xbee3432d, 0xbdf0d2a4, 0xbec3bddd, 0xbda289ac, 
    0x3ecfce3a, 0x3e101a76, 0xbec23ef7, 0xbf61689a, 0x3e31e23e, 0xbe49335e, 0xbfb867ff, 0x3e7fbbf5, 
    0x3f7116f0, 0x3e6acc9d, 0xbeda36ad, 0x3d8a5542, 0x3d8ea14d, 0xbe5f1f50, 0x3e0a5bd9, 0xbfa27157, 
    0xbee707d5, 0x3e29f51c, 0x3e9e72eb, 0x3e41ccb1, 0xbe64f88e, 0xbfebaf6c, 0xbeb4d1e7, 0x3e8c2939, 
    0xbef156bd, 0x3e7c7324, 0x3eebd85e, 0x3ea6f534, 0xbeab010c, 0x3c424483, 0x3e5f135e, 0x3e1aeaec, 
    0xbec5ae65, 0x3efbd890, 0x3e99214b, 0x3f075fcd, 0xbe9dc20b, 0x3dfdf8ee, 0x3e496e3f, 0xbe2de4f7, 
    0x3e674df0, 0xbef798dc, 0x3e448105, 0x3f0dd773, 0x3dececc1, 0xbe03978f, 0x3e477f59, 0xbdec9074, 
    0xbdb24660, 0x3ecfb1f2, 0xbebc2d54, 0xbead0e0f, 0xbea31e08, 0xbf9255b8, 0x3dc9c999, 0x3c1a976d, 
    0xbedd9e25, 0x3e9207dc, 0x3e0a8147, 0x3e8343b5, 0x3e8dd8a5, 0xbf2ffd5f, 0xbf7ceb57, 0x3e7ca16a, 
    0xbf28e1d8, 0xbda5f1e8, 0xbf349aa6, 0x3e4eb31e, 0x3d0aac29, 0xbe9e491a, 0x3d83d253, 0xbe2b0b3d, 
    0x3e768681, 0xbf828f6c, 0x3ecb9b55, 0xbdd888d2, 0x3e48bb99, 0xbf61218b, 0x3f0d854b, 0xbe496394, 
    0x3e0cd973, 0xbf6c74dd, 0x3f2567f7, 0x3d844913, 0x3e69a130, 0xbdf29f6c, 0xbade0eb3, 0x3d2c4157, 
    0xbe27a1ca, 0x3e052011, 0xbe4eefa7, 0x3e997b70, 0x3cef8341, 0xbf845c63, 0xbf1e8d11, 0x3e88353f, 
    0xbf44f0a5, 0x3f4156c5, 0x3e1c4e43, 0xbe2fcad2, 0xbf67c3d2, 0x3eb54e05, 0xbf46b3bd, 0xbc2a098a, 
    0xbe059176, 0x3f10cf65, 0xbe0b1f0b, 0x3f03ca0a, 0x3ec1a688, 0xbe4ee3d7, 0x3f487490, 0x3dd3e4aa, 
    0xbe510171, 0x3f23db1c, 0x3ea8ebcd, 0xbf1c1387, 0x3e1d1467, 0x3f62c075, 0xbd5b0e48, 0xbed62985, 
    0xbf58ef45, 0x3da4d6bf, 0x3e82c8f2, 0xbcbf53a6, 0xbf3fdba7, 0xbf5cd491, 0x3e9f579f, 0x3f356a0c, 
    0xbdf37408, 0xbe7b6189, 0xbe4f33d4, 0xbe3a10c8, 0xbe6cdf57, 0xbe51e1a3, 0xbe572c71, 0x3c5352e4, 
    0xbe1b390c, 0x3dce863d, 0x3dc780b4, 0xbecf0523, 0xbe6b28f3, 0xbecbada6, 0xbd10a45e, 0xbd06d12b, 
    0xbd18fc3e, 0xbde53916, 0xbed0e8b3, 0xbd6cc39c, 0xbe976f8c, 0xbc639acb, 0xbe7de0cc, 0xbe517f33, 
    0xbe25d1dc, 0x3ccf2df0, 0x3e0e992f, 0xbe2f149e, 0xbe33eb81, 0xbe103308, 0xbd67174f, 0xbd11d306, 
    0xbebe6406, 0xbe4358ae, 0xbe77251b, 0xbb029fc8, 0xbe264bd2, 0xbd431bad, 0xbec6e0c2, 0xbdf72505, 
    0xbe4e1e7e, 0xbf0c16a2, 0xbe7e891b, 0xbe4f066b, 0xbeb60b87, 0xbf0e3e45, 0xbe87a063, 0xbe1955e9, 
    0xbe16ae26, 0xbe232b45, 0x3cc71954, 0xbe2f7c56, 0xbe726e10, 0x3cfa2695, 0xbed05061, 0xbe291388, 
    0xbe316ed1, 0x3c44fd1c, 0xbe5db61f, 0xbdf95af5, 0xbe1f90dc, 0xbdc4de5f, 0xbe183daf, 0xbe8b02e8, 
    0xbe8566aa, 0xbdcd71d9, 0xbe371dea, 0xbe22723f, 0xbd245e21, 0xbe52fe21, 0xbe765979, 0x3dbc9937, 
    0xbe20fdee, 0x3d907a6a, 0xbe4f340f, 0xbec1feee, 0xbe3f96b2, 0xbd63adf4, 0xbe11be42, 0xbe2ba2d8, 
    0xbdf3adc6, 0x3cc08685, 0xbd52e407, 0xbd8cab75, 0xbe2c38db, 0xbd85c673, 0x3925c7a6, 0xbeab28e6, 
    0xbe86a500, 0xbdc569a9, 0xbea4d28b, 0xbd096909, 0xbd6a272c, 0xbe4d6416, 0x3de0612a, 0xbde53511, 
    0xbf2f2ff8, 0xbe90a56e, 0xbfb07f3f, 0xbf821cc3, 0xbd07fd46, 0x3e99df69, 0xbf5d9670, 0xbec9f4c9, 
    0xbe9a515f, 0xbf9a79d6, 0xbf204ffb, 0x3deb8e08, 0x3e952185, 0x3eaf8f5d, 0xbef9d563, 0xbe5adfc3, 
    0xbeafc5d8, 0xbd80fd46, 0xbede9adc, 0xbfa03cba, 0xbcf8bed6, 0xbbd8a2d0, 0xbf793d7b, 0xbbc0274d, 
    0xbe7aa079, 0xbf4c3ba6, 0xbf627004, 0xbef50e89, 0xbe4a3330, 0xbe1ca9e0, 0xbe6f6bb0, 0xbfbcbceb, 
    0xbe4f2050, 0x3d8446d8, 0x3f49a631, 0xbeb62f20, 0x3edaa5b9, 0x3f8f19df, 0xbe9e0c3b, 0xbe658d4a, 
    0xbfec1950, 0x3e7f8410, 0x3ed48606, 0xbe003964, 0x3f389506, 0x3d38f7e8, 0xbf9e49ce, 0x3d7f3833, 
    0xbf23f4ca, 0xbda7fa5e, 0xbd8d47ea, 0xbf3d6a83, 0xbf964e2d, 0xbc60941f, 0xbda3857a, 0xbf2fb254, 
    0xbf91b4a4, 0xbf8ca9d1, 0xbe5bf425, 0xbe6b67e5, 0x3ee9a41a, 0xbd576f97, 0xbd538dd1, 0xbec8669b, 
    0x3e59896d, 0xbfa3097e, 0x3f1f1720, 0xbec555d7, 0xbf09af69, 0x3ed4407b, 0x3e3018bf, 0xbe4dd7f8, 
    0xbef26ed7, 0x3e479f66, 0x3ef670cc, 0xbf0ca93c, 0x3eaf345f, 0x3f375d98, 0xbf2d9e4b, 0x3f2ddf66, 
    0x3eb697e6, 0xbf1b9654, 0xbff1cfc6, 0xbfac7055, 0x3eeda3b4, 0x3fbc21d6, 0x3f127a4b, 0x3ed23489, 
    0xbea9e8be, 0x3eecc43b, 0x3f94b9d7, 0x3e1ac509, 0x3edef47a, 0xbf7f4629, 0x3e1de7ca, 0x3eb95509, 
    0xbf8c25e5, 0x3e977f12, 0xbecd1bd2, 0x3f9ae9c9, 0xbf46c87f, 0xbeb8df79, 0x3e51e2aa, 0x3e8eb25c, 
    0x3ebe71b4, 0xbfbd8369, 0xbfa823f6, 0xbf9f96ad, 0xbd4d0106, 0xbf116388, 0x3e3a77ba, 0x3f0972ca, 
    0x3ea5d611, 0xbf71d231, 0xbf430aae, 0xbe9d58b9, 0xbe301654, 0x3e6849f1, 0xbef658ae, 0x3f05203e, 
    0x3deb0313, 0xbdd66f79, 0x3ec0038e, 0x3ec084ad, 0xbf844b41, 0xbad0ebcb, 0x3c8bd573, 0xbd7c7a34, 
    0xbf34e06a, 0x3e6f1f69, 0xbe58653a, 0x3f085693, 0xbe588647, 0xbf01b1bf, 0x3e251c0f, 0xbe032015, 
    0xbedbc39b, 0xbe10e8e4, 0xbe9641aa, 0xbe938d1a, 0x3ee72b15, 0xbe719c8d, 0xbed3db6d, 0x3f0b7133, 
    0xbda0765c, 0xbb722891, 0xbee391a9, 0x3d6ae040, 0xbe553f1f, 0x3ddc6fde, 0xbdecc45a, 0x3ec68798, 
    0x3dce964e, 0xbcf74e8c, 0x3ef2bb87, 0xbb485172, 0xbdcd9c53, 0x3f14d95e, 0x3e931582, 0x3dcd17eb, 
    0xbebf84c4, 0xbebcef8a, 0xbd0b18a2, 0x3f129f85, 0xbf117738, 0xbeae0606, 0x3f0f6c74, 0xbf250aae, 
    0xbf902bbb, 0xbc64a3b8, 0x3d86cde3, 0x3dd00ef2, 0x3f31186d, 0x3e72ef66, 0x3eb45524, 0x3ebae264, 
    0xbf09db30, 0x3e9a6d6b, 0xbf96ad2d, 0xbebbc634, 0xbbd3373d, 0x3ee2772b, 0xbd8b8b9c, 0x3ef060b3, 
    0xbdc8889a, 0xbe1e2d2a, 0x3ea97ecf, 0xbcd32f19, 0x3e48353d, 0x3c7247ff, 0x3e0cc5c0, 0xbf01658e, 
    0xbe820562, 0xbdcf9e29, 0xbe2283ee, 0x3f1ecfe8, 0xbd08ac2b, 0xbebc5d6c, 0x3d472acc, 0xbdb5f9a8, 
    0x3e4f6c9b, 0xbf2485f0, 0x3da376fd, 0xbde06a01, 0x3dbb0494, 0xbd1e891f, 0x3f69f9c4, 0x3f51ed40, 
    0xbe446c7f, 0xbecd235e, 0x3e509c13, 0xbec744e9, 0x3efa13a8, 0x3ef945b4, 0x3dd3f741, 0x3f01d2d9, 
    0xbef916e7, 0xbe777fb1, 0xbf3410ee, 0x3f32dd79, 0x3cf80532, 0xbefce5ce, 0xbe3ab02c, 0x3ea13787, 
    0x3f0c628c, 0xbe7d7869, 0x3dbe0841, 0x3ec51d07, 0x3e6e5a5a, 0x3d697de9, 0xbe120ff3, 0x3cfcd98d, 
    0x3d9eadd1, 0x3e0c72d2, 0xbe1014ff, 0xbe11ae82, 0xbe8d2635, 0x3ea66b57, 0x3f55aec4, 0x3d1a12be, 
    0xbeb09a30, 0x3ebc048a, 0x3d49df82, 0xbe826b66, 0x3e0629d6, 0x3eee9062, 0x3e845114, 0x3e5e5a93, 
    0x3e9c37f6, 0x3e55603d, 0xbf13a354, 0xbe88c548, 0xbd3e9755, 0xbe8e27ce, 0x3ed90cbb, 0x3edc6998, 
    0x3e9c0fa5, 0xbd782dbd, 0x3eea22f3, 0x3e8f3b7f, 0x3e8c7e1c, 0xbec82167, 0xbe5645a2, 0xbd02d08a, 
    0x3ef37fec, 0xbec1b3b7, 0xbe0563dd, 0xbf1d2283, 0xbf0c14f6, 0x3f19ccb5, 0x3f139048, 0xbe613cf7, 
    0xbef4273f, 0xbf49f2c6, 0x3e8d7e48, 0x3e970ee6, 0xbe6fc0be, 0xbdf77e97, 0xbed64094, 0xbe3ee569, 
    0xbe2fbb7d, 0x3ec70be9, 0xbe262c2f, 0x3d4f92cc, 0xbe49023c, 0xbeeae6d1, 0x3f01f572, 0x3f3aea62, 
    0x3e68939f, 0x3bb2d56e, 0xbf3a99fb, 0x3e07a8c8, 0xbedded1c, 0x3e4910ec, 0xbdad53f1, 0xbe9642b0, 
    0xbe0a6d04, 0xbf4c3aa9, 0xbd7e5fae, 0x3dad7e7f, 0x3e51d66c, 0xbf116542, 0x3f006e97, 0x3f07b42c, 
    0xbeda05a4, 0xbeadfcf4, 0xbec27612, 0xbe7c7ac8, 0x3edff561, 0x3e2fa47f, 0xbdb6a33e, 0x3e9c9a6b, 
    0xbeabb0c2, 0x3f09752d, 0x3a7e0487, 0x3e4ce03b, 0xbfa444fc, 0xbf0afa0d, 0x3c651c67, 0xbe16a234, 
    0x3eccca65, 0x3cd81e44, 0xbf06f5c1, 0x3f098ab0, 0x3c598c07, 0x3d32345e, 0xbf1e6dcd, 0xbed9e377, 
    0x3da8f0f6, 0xbf9aa9d5, 0x3efe0de2, 0xbf89b77f, 0x3d38a155, 0xbf3d6210, 0x3eac91e2, 0x3e9008f1, 
    0x3e6ed7d5, 0xbf5669af, 0x3e87cadf, 0x3b83a364, 0x3df53ce4, 0xbebf2b4d, 0x3ed83257, 0x3ec613d1, 
    0x3e276d2b, 0xbd26033e, 0x3e34ef19, 0x3d423bdc, 0xbf48c2b7, 0xbe916439, 0xbe915119, 0x3e758d20, 
    0x3ea36df7, 0x3ef98fdc, 0x3b6b14ba, 0x3e936792, 0x3ebfb9b8, 0x3e4e24a2, 0xbf81c364, 0x3db10c38, 
    0x3de49198, 0x3f10067b, 0x3f4e4d1e, 0x3e0c4922, 0x3e5de605, 0x3d902b28, 0x3df0a1c1, 0xbf466ef5, 
    0xbd8a8fe1, 0xbdc1eeb0, 0xbda4813b, 0x3de2e644, 0xbeda59be, 0xbf524f6b, 0xbc8f728a, 0xbe8e89c4, 
    0x3df0f933, 0x3d12d37f, 0x3f466c65, 0xbd1d466c, 0x3c260698, 0xbf3196ed, 0x3e8d8dfd, 0x3e86582e, 
    0x3f5dc16f, 0x3dded333, 0xbe346ba4, 0xbf0e6f56, 0x3eade8ef, 0x3eb20c60, 0xbea479d2, 0xbd4094cf, 
    0x3cae2e17, 0x3f321228, 0x3ea024f3, 0x3eccd063, 0xbe5f582b, 0xbeefcbd6, 0xbe8f6819, 0xbf620399, 
    0xbe6448fa, 0x3f2e3a23, 0xbd8a83c6, 0xbde48f3c, 0xbf021367, 0xbf10840d, 0xbf8c87c3, 0xbf64f3b4, 
    0xbf9aa739, 0xbbb0a2eb, 0x3ed46d4c, 0xbfb44dfa, 0x3dfc62de, 0x3ef1ef16, 0xbf83f1e4, 0x3eb6d7ea, 
    0x3db339ac, 0x3e84cf5d, 0xbf7d4297, 0xbec8d2ad, 0xbe390079, 0x3e7dfde1, 0x3f22181e, 0xbf497e42, 
    0xbe3d8f47, 0x3e091954, 0xbeb4c733, 0xbcebdc0e, 0xbf014846, 0xbe055c25, 0x3e43fb13, 0xbe3c31ec, 
    0xbe34b093, 0x3e678ff7, 0x3d57e4a1, 0xbefdd70d, 0xbec70f10, 0x3defda03, 0xbfa3fc77, 0xbf3fef7e, 
    0xbf3646b3, 0x3c56a899, 0x3c808326, 0xbef4a37f, 0x3e432b12, 0xbf0e1c9b, 0xbe51ece0, 0xbf24ee7e, 
    0xbea33469, 0xbeeaee3a, 0xbf3fc5f2, 0xbe26e39f, 0xbfb16f0b, 0x3ea43b71, 0x3f478a57, 0xbfae89a5, 
    0x3de26442, 0x3f2870fa, 0xbebc3052, 0x3ef1c4eb, 0x3ef56d2a, 0x3ec1cf12, 0x3db744cd, 0x3fc7f5f7, 
    0x3de76755, 0x3e7b0013, 0xbf580274, 0xbf7b8f1d, 0x3ebd2635, 0x3fa872ff, 0xbe350a93, 0x3f145121, 
    0xbe97b8be, 0xbe32ea89, 0x3f14ee1a, 0x3e6fb992, 0x3f31de50, 0xbfc03ba7, 0x3f1f6dd7, 0xbf3f50e2, 
    0x3ea54d91, 0xbf554e96, 0xbf7aa680, 0x3e075ec0, 0xbe4f9f5a, 0xbebd4d9e, 0xbf8c42e6, 0xbedc7954, 
    0x3e672334, 0xbcde2d3b, 0xbfa29d8d, 0x3f191f30, 0xbf7a2a12, 0x3e865a49, 0xbe486a72, 0xbf9fd886, 
    0x3d4177d3, 0x3e3d65ab, 0xbf18ea4d, 0x3ed038c6, 0xbfb2d20a, 0xbfb029ce, 0xbe40d89f, 0x3e1e7545, 
    0xbfc44ce8, 0xbec7879e, 0x3df9adbb, 0xbcc069be, 0x3e838ec3, 0xbec225e1, 0xbf2203c7, 0xbd3a2826, 
    0x3e661245, 0x3ee4f449, 0x3c9e703d, 0x3e96e896, 0xbea7e59a, 0xbec95b6a, 0xbec2fafd, 0xbdbe14d3, 
    0x3e596f5e, 0xbf76bf1e, 0xbf7e0619, 0xbe897173, 0xbf0b72cf, 0xbeeef3ca, 0xbe8647a8, 0xbf21ee70, 
    0x3e80dd2e, 0xbf7c3591, 0xbf2d0150, 0xbf6cf231, 0xbfc4b49c, 0xbe431311, 0x3e9113a7, 0x3e15195c, 
    0xbe18fafe, 0xbf1f0d13, 0x3eed3042, 0x3ed259e1, 0x3e8f601e, 0xbe24bba7, 0xbf21a0af, 0x3ee2e33a, 
    0x3f3f6d86, 0x3f26166b, 0x3f290b29, 0x3f0602c6, 0x3e94f59d, 0xbe532d30, 0xbeae8f07, 0x3ec76ad0, 
    0x3e56a326, 0xbfa2a358, 0xbbe79238, 0xbf2cf046, 0xbd36999f, 0xbe8f0877, 0xbeb6fc42, 0xbb25a55d, 
    0xbd64bce1, 0xbf92324f, 0x3d368a1b, 0xbf30725e, 0xbebffc42, 0x3e42933e, 0x3e8e97ac, 0x3cd6c711, 
    0x3f56dc96, 0x3e346bac, 0x3e9787f0, 0x3e89c4a3, 0xbe2c6e38, 0x3b6cd3df, 0x3da5bd49, 0x3f611fbb, 
    0x3f2c1093, 0xbef90555, 0x3ceb6f81, 0xbf400404, 0xbdf4a687, 0xbebfddd8, 0x3e93732b, 0x3f07a2e6, 
    0xbf419d6a, 0x3ee8d398, 0x3f2fe5bf, 0x3e127e65, 0xbefc0c09, 0xbdb2bb65, 0x3ed87cd8, 0xbec6c586, 
    0xbea50b51, 0xbd8826c1, 0xbe31d70c, 0xbc23d0ee, 0x3e7c7cd1, 0xbeaa6a06, 0xbe1c107b, 0xbeeebd25, 
    0x3e427504, 0x3ee7e14d, 0xbf6fee97, 0xbe72ba7b, 0x3f1b6c8a, 0xbf67a60e, 0xbdee4c79, 0x3f696f98, 
    0x3dcaf776, 0xbf47eb15, 0xbe5c2396, 0xbdf5b731, 0xbf48ceb0, 0xbe33245b, 0xbe25e7aa, 0xbe85dd50, 
    0x3da6d618, 0x3ebe2eb0, 0x3f473b04, 0x3ea9e7dc, 0xbc754db4, 0x3e9e1928, 0x3f509d30, 0xbe6dd8ed, 
    0xbd3499f2, 0xbd86f84e, 0xbe8c0eb9, 0x3f5d1fca, 0x3e4811b3, 0xbdd3aafd, 0xbea07319, 0xbe845b1e, 
    0xbf64a73d, 0x3e07f1f1, 0xbf6ba152, 0xbea338e0, 0xbee5dd15, 0xbe805241, 0x3f195f1a, 0x3df00d2d, 
    0xbe95c0a0, 0xbe9914b1, 0xbf75c2cf, 0x3f16871a, 0xbf51ba58, 0xbf3d1ee6, 0x3eae216a, 0xbf4d720b, 
    0x3f5a51ae, 0x3d07b07d, 0xbd92bb32, 0x3e84cecb, 0xbf127973, 0x3d4df33f, 0x3f2f7d1b, 0x3f1e0a2c, 
    0xbe3b960d, 0xbf0b4514, 0xbf17b59f, 0x3f422104, 0xbecd0ace, 0xbea4a7a1, 0xbf52e62a, 0x3ec2ac0c, 
    0xbf8b3fd1, 0x3d842ad4, 0xbe3682dc, 0x3e4395d5, 0xbf0e3339, 0x3d3e10dc, 0x3f21c0c0, 0xbf15560b, 
    0xbe98a01e, 0xbe411b18, 0xbee57755, 0xbf6ff6a0, 0xbed809d9, 0xbf9bc050, 0xbf9e5855, 0xbf04b2a7, 
    0xbd829103, 0xbe49f298, 0x3f2e5420, 0xbf4e52de, 0x3e129d20, 0xbd64ed91, 0xbe1a1fca, 0x3e1480a8, 
    0xbe58c347, 0xbf1a093d, 0x3e55c997, 0xbf9544c7, 0x3e2fc327, 0x3e8101af, 0x3eaa8a75, 0x3e515491, 
    0xbefb49fd, 0xbeb7712c, 0xbfbee997, 0xbf31b1f8, 0xbe097926, 0xbf35499a, 0x3f356d0a, 0xbfdab847, 
    0xbf944457, 0xbb982084, 0x3f0170ce, 0xbfa5ae2e, 0xbecdbb35, 0xbdd1dbeb, 0x3eb54449, 0x3dc59b52, 
    0x3efd6291, 0x3e615553, 0x3f4170d2, 0xbe9497ea, 0x3ec32d35, 0xbd4ef67c, 0xbf0cde6d, 0x3c67727d, 
    0xbf0fe630, 0xbea6996b, 0xbef7706d, 0xbce03af6, 0xbecd09b4, 0x3e47b0af, 0x3df7fbab, 0xbef2db57, 
    0xbef0c2f8, 0x3f18c228, 0xbd9b857c, 0xbe9f4226, 0x3e367da5, 0xbf22bb63, 0x3f01c2de, 0xbfa3cb53, 
    0xbecb9708, 0x3eb38298, 0x3ebc3e34, 0xbf026b98, 0xbf7a2711, 0xbe90cc2e, 0x3f166cd4, 0xbf3f3139, 
    0x3e686fe6, 0xbca44261, 0x3d447ea0, 0xbf5154ad, 0xbcd83261, 0x3d0d6e98, 0xbdd046ef, 0x3cf623e5, 
    0xbd51ce93, 0xbf515285, 0xbf114fec, 0x3eaabc65, 0x3cf49542, 0x3ee8ae0d, 0x3da6600f, 0x3e38cc82, 
    0x3f05c929, 0x3f299ea2, 0x3f6e0600, 0x3e584cf5, 0x3ce6b201, 0xbf8fd347, 0x3f0c69a6, 0x3efcdef5, 
    0x3f3961a1, 0x3e92e6ad, 0x3f1bb96e, 0x3f06b120, 0x3e801607, 0x3ed7db9c, 0xbf14a4dc, 0x3ef2b9fe, 
    0x3f23c809, 0x3dc56d61, 0xbf8e7101, 0x3ef2f4d0, 0xbe909b83, 0x3c9b4bca, 0xbe9b2b87, 0xbef5ba0b, 
    0x3e3e3ee0, 0x3eb4eb5b, 0xbea34d59, 0xbf9807fd, 0x3f75eaa7, 0xbd8a317a, 0x3e684233, 0xbe37c9c1, 
    0x3e84ad1d, 0x3ddb7681, 0xbe336221, 0x3f33aca5, 0xbf3f9820, 0xbe0ab574, 0xbf821030, 0x3f0be1e7, 
    0x3e3ae1a4, 0xbe6f209c, 0x3da0fe2a, 0xbf122d50, 0x3d791dea, 0x3e81474f, 0xbe2f1d30, 0xbea72893, 
    0xbcbc396e, 0x3dd12f27, 0xbf2f8c5a, 0x3e86c028, 0xbee892f8, 0xbed3bc8f, 0x3c2a35c8, 0xbd012039, 
    0xbf668f7d, 0x3eb2b6a2, 0x3e65533b, 0xbf483d29, 0x3eb93c08, 0x3ed88259, 0xbf67036e, 0xbf7bcb8e, 
    0xbe627235, 0x3ed561f8, 0xbf2e3fd4, 0x3e78706c, 0x3c608c38, 0x3e1c3b03, 0xbedca53d, 0x3ee50f74, 
    0x3cb07134, 0xbf869d97, 0xbf32f076, 0xbe30fe35, 0x3ea55879, 0xbf202dd4, 0x3f066432, 0xbea7e7da, 
    0xbf3b3b6e, 0xbef82525, 0xbea9cfc1, 0xbe9dd743, 0x3e2d95f7, 0x3ec73747, 0x3f33e596, 0x3f84775c, 
    0xbf04541c, 0xbe5bb959, 0xbeaa03ec, 0xbde9c478, 0xbdcfe18a, 0x3f82e9f5, 0xbf9ddd60, 0xbefd3eaa, 
    0xbf256c4f, 0x3c1cc751, 0xbf7b4591, 0x3d38c69a, 0xbe5e4f15, 0x3f2e248e, 0x3ec0cd5b, 0x3db993c7, 
    0xbf293981, 0xbe51e726, 0xbeb22662, 0xbe8fda7b, 0xbf5a0d76, 0xbd8fd85a, 0xbe4569ce, 0xbf3c48f1, 
    0x3d149980, 0xbea4ec57, 0xbeb640f3, 0xbf231358, 0x3f192870, 0x3f3e87c2, 0x3e8309b0, 0x3e7f1505, 
    0x3c6f8d4e, 0xbd97b38d, 0xbf26c749, 0x3ecb8df0, 0xbdd234c0, 0x3f094e95, 0x3dcc1f24, 0x3bcc666e, 
    0x3ecfb9ed, 0xbf99902f, 0xbf0bcfd9, 0xbd72d202, 0x3ccd874b, 0x3e92ac86, 0x3edafa0d, 0x3ea9feaf, 
    0xbf0f9ceb, 0xbf8ec7d3, 0xbf5463c6, 0xbf0c19b7, 0xbf3aa011, 0xbf11d6b4, 0xbd121060, 0x3cbd6f89, 
    0x3eaff237, 0x3e88049a, 0xbeb0c2c4, 0x3e91da6f, 0x3f3814d6, 0x3f4b40a1, 0xbd66c7fe, 0xbc84a004, 
    0xbe41d44b, 0x3cfa12a7, 0xbf292c87, 0x3df518c3, 0xbea64bef, 0x3e5d9d09, 0xbdf09e60, 0x3e38e745, 
    0xbe022236, 0xbf5ce89e, 0xbe240048, 0xbeb30c15, 0x3f534cfc, 0xbe8c9d3f, 0x3e2d13ff, 0x3e242d47, 
    0xbea77b0d, 0xbfd701d3, 0xbf4bbe0c, 0xbcb84b18, 0xbf1399f0, 0xbf1978e2, 0x3d453ae0, 0x3e9c65d3, 
    0x3f145075, 0x3ebb3fa2, 0x3ea63a9b, 0x3f33932c, 0x3f2266fa, 0x3ea042fe, 0x3eceb058, 0x3df811b9, 
    0xbce45577, 0xbda0d3c2, 0xbd00a6d8, 0xbd6d2512, 0x3e79ca9f, 0x3ead540e, 0xbd9a0887, 0x3f0adc00, 
    0xbe034c70, 0xbfe4c97d, 0x3f18e149, 0x3e069263, 0x3dc3b705, 0x3deff533, 0xbe5b4d4a, 0x3d08e243, 
    0xbf0e1deb, 0x3e6b82ec, 0xbd19d33b, 0xbf92aa58, 0xbf6d8cf7, 0x3f1d53c4, 0x3d8e7f93, 0xbf32971f, 
    0xbd712ed8, 0xbd9db971, 0x3e935948, 0x3e60d446, 0x3e27e4e1, 0xbc856b20, 0x3e2db7fb, 0x3d01e2f9, 
    0x3d193683, 0xbde72f7d, 0xbf62bb69, 0xbe79449e, 0xbe42e8cd, 0x3dc5a027, 0xbd432268, 0x3eaf0b30, 
    0xbdb332c9, 0x3e530c4f, 0xbb4da14e, 0xbcd9ce9f, 0xbedb583e, 0xbf880beb, 0x3d574925, 0xbeb5e8c4, 
    0x3ea6b813, 0xbe9cab3a, 0x3eb41310, 0x3ec2a600, 0x3e46731e, 0x3e5f8e23, 0x3e988c62, 0xbf3b3c3d, 
    0x3cd193c6, 0x3dae157c, 0x3e979455, 0x3dc41350, 0x3e99b6ca, 0xbcdf4ba2, 0x3e0c000e, 0x3d31c594, 
    0x3e9dc853, 0xbec7d03b, 0x3e278847, 0x3ecc02a4, 0xbef6bacb, 0x3e1d2a3f, 0x3f1c4264, 0x3ede7b13, 
    0x3ee50dfb, 0x3e0977f2, 0xbe36e545, 0x3d559486, 0xbcc6b825, 0xbeb16b77, 0xbe8ff873, 0x3e4fbdfd, 
    0xbd28d27e, 0xbe06cb01, 0x3e2a16b7, 0xbdc3dc28, 0x3ec49513, 0x3f7bec44, 0xbcef9438, 0x3e4a1e15, 
    0xbebed2ae, 0x3f6c3b66, 0xbcd1a1d0, 0x3e2b343c, 0x3f0095d7, 0x3ecb3d14, 0x3ebf90f7, 0xbeabaf5e, 
    0x3f1ca8a7, 0x3f05d6d9, 0x3f2b5c52, 0xbdeaffb6, 0x3e3a3f39, 0x3ea30ca0, 0xbd53a485, 0xbe66041b, 
    0x3e6ca5f1, 0x3ec9f468, 0xbf5fffdd, 0xbe569d32, 0x3e746ac8, 0xbee75fa7, 0x3d389e44, 0xbe193aec, 
    0xbf0ff495, 0x3e8de625, 0x3f1b063f, 0x3e953595, 0xbea51f5c, 0x3ecc6376, 0x3ebdaee7, 0xbe18d045, 
    0xbf276b37, 0xbd8a1f7a, 0xbf9647b5, 0xbeff38bf, 0x3ea2c0ad, 0xbf381d9d, 0x3da32c62, 0x3e0627aa, 
    0x3ea97722, 0x3f11d266, 0xbc22d0a9, 0x3edec9a7, 0x3e2a9fe5, 0x3def8738, 0xbec14705, 0xbe22417e, 
    0xbed26940, 0xbd77684e, 0x3da19f92, 0x3f1d8afa, 0xbf261f6a, 0xbdf7bbb2, 0xbf423326, 0xbe97126a, 
    0xbf6cb12c, 0x3ead3423, 0x3e59664c, 0xbe9f17bd, 0xbed7d293, 0x3e193d34, 0xbd9fa1a4, 0xbef6c7ef, 
    0xbf3fd297, 0x3e1a93e2, 0xbf62a37d, 0xbf1e6945, 0x3e9fe1d9, 0xbe05d2ad, 0xbf227c71, 0xbd57cf2d, 
    0x3d294971, 0x3e547fad, 0x3dcdd916, 0x3df8e933, 0xbe265545, 0x3cb55ef9, 0xbf82ab01, 0xbea8bdb6, 
    0xbeaf64a2, 0x3dc1dc83, 0x3e7c3b8c, 0x3ecda24c, 0xbf11fdb5, 0xbf27b1f4, 0xbdf7658f, 0xbe646dbc, 
    0xbf3633dc, 0xbd59e4c2, 0xbef2f619, 0xbf5d9c40, 0xbf6a0bb7, 0x3eae0b69, 0x3e85c841, 0xbf82789b, 
    0xbe9a7cb1, 0x3e5d3dd5, 0xbe5eb320, 0x3f0edd9a, 0x3f6c41f9, 0x3ee084ea, 0xbe997c47, 0x3d4d4eb8, 
    0xbec8aa3e, 0xbe1cf76c, 0xbe29e0d1, 0x3e1a7ddf, 0xbcc48e1a, 0x3e4fef13, 0xbf89fa43, 0xbe3b6e87, 
    0xbedce6ba, 0xbd680b1a, 0x3e9a1b85, 0x3ed6a373, 0xbdfa2fc1, 0xbf7d78ea, 0x3e4c22cd, 0xbd3f7d70, 
    0x3e9484a7, 0xbec0332a, 0x3f17eec2, 0x3eaa9380, 0x3d5374d7, 0x3d387c31, 0x3f067bc1, 0x3e208507, 
    0xbf0df3d8, 0x3ec3183f, 0x3f2defb0, 0x3f160725, 0x3e9f2655, 0xbf0640cb, 0xbd3563c1, 0xbf063535, 
    0x3f5b1afa, 0xbe835285, 0xbe0bb1c5, 0xbe384fdb, 0xbeddc2bb, 0xbdab5f97, 0x3b1995f4, 0xbdb94d58, 
    0xbf8bec57, 0x3e93fcc8, 0x3ea4c576, 0x3f549982, 0x3f4f08ad, 0xbf4bf013, 0xbeec119e, 0xbfac2cef, 
    0x3e282985, 0x3ebdd313, 0x3e96bb8b, 0xbf276198, 0x3ee95dd2, 0x3e9e7016, 0xbe14cc0b, 0xbf197d9d, 
    0xbf7a7ea3, 0x3d03d62b, 0x3ef4e977, 0xbe7cc912, 0x3e530dbd, 0xbef66e72, 0xbf44cd9c, 0xbe0dd83c, 
    0x3f3a0129, 0xbf0e383a, 0xbda006d8, 0x3e804f81, 0xbe8c7c04, 0xbe9850db, 0x3cf7436a, 0xbf0f9aad, 
    0xbea1f643, 0x3e054278, 0xbf457b7b, 0x3ea9fe6e, 0xbeb06254, 0xbdd2b9fd, 0xbf05cc43, 0xbf037620, 
    0x3e7b9b75, 0x3ec13800, 0xbed0753d, 0xbe9d686a, 0xbc8ad498, 0x3f23ea06, 0xbf2553d4, 0xbf80a508, 
    0x3bd90f44, 0xbe5a93d2, 0x3f1085eb, 0xbed361ba, 0x3ef132ef, 0xbf3ee754, 0xbca8e068, 0x3e411ddc, 
    0x3d53cc61, 0x3df564f1, 0x3e19ab65, 0xbe73a117, 0xbde6a6e4, 0xbe2230e7, 0x3e287c76, 0xbd7fb0e7, 
    0xbefd6cef, 0xbeda7347, 0x3ee1dd8f, 0xbe1592bd, 0x3ee3ddd6, 0xbee8178f, 0xbf24cbfb, 0xbf39d3de, 
    0x3edb019f, 0xbf02c128, 0x3eb97608, 0x3f1aa951, 0x3f1395fe, 0xbf0aeabe, 0xbdad09b2, 0xbf16ed86, 
    0x3f263bdc, 0xbfaabb99, 0xbe55a3bb, 0xbe680515, 0x3d616026, 0xbef2b868, 0xbeef6695, 0x3d93e1c1, 
    0x3ec093ba, 0xbf0bbe92, 0xbeb129b5, 0x3c1fdc4e, 0xbfad3ec6, 0xbf799bc5, 0xbe15c55f, 0x3f417b55, 
    0xbf30bd21, 0xbf0930c4, 0x3e460797, 0x3d6d4440, 0xbf293fb0, 0x3e7468aa, 0xbf74c5e4, 0xbd807714, 
    0xbd966109, 0xbfabd197, 0x3f108e78, 0x3f1f50bc, 0xbe0d5cdc, 0xbe50444e, 0x3e15004f, 0xbe60fa5c, 
    0xbcfc5d40, 0xbf1220de, 0x3eeae427, 0xbe85d8bf, 0x3d8e7f5c, 0xbefc617a, 0x3d95361a, 0x3bcfbcb5, 
    0x3d70b6be, 0xbf5ae7e9, 0x3ce93e4e, 0xbf241767, 0xbf325968, 0xbf0fe869, 0x3f26fa2c, 0x3eb7a5ca, 
    0xbed7655a, 0x3cd09c59, 0xbe2ab6bb, 0x3eab2807, 0x3efa6902, 0xbf02c2af, 0xbf6a21c8, 0xbf23e405, 
    0xbe022254, 0xbefed000, 0x3e1cd3c9, 0x3e880681, 0xbf411ca9, 0x3f304012, 0x3e86a1d0, 0x3e3ef363, 
    0xbf123198, 0x3f092d32, 0xbeb1f209, 0x3e89b24a, 0x3ede8d3f, 0xbe877091, 0x3e9bb706, 0x3f10984b, 
    0x3f32395c, 0xbd68588b, 0xbe537dc4, 0xbed5b518, 0x3eb5999a, 0x3f5fa162, 0x3ebcc6cb, 0x3dc65789, 
    0xbf161960, 0x3efc0fe5, 0xbedb2b8c, 0x3e803be3, 0xbe87de7d, 0xbfe97996, 0x3ecc8964, 0xbf6fab8a, 
    0x3d02b8ae, 0xbeac48e1, 0x3e342410, 0xbf957777, 0xbee780d6, 0x3e1a7cec, 0xbf0f155d, 0xbf0627f8, 
    0xbe9dacc8, 0x3f35888a, 0x3e36ad1b, 0xbf0e7dc2, 0x3f070b3c, 0x3e81d462, 0xbe379d4c, 0x3f2978e7, 
    0xbab00e02, 0xbdf45992, 0xbefda69b, 0xbe81697d, 0x3d8e10a1, 0x3f37f616, 0x3dcb0be2, 0xbdbd9d62, 
    0x3d82279e, 0xbda35d14, 0xbfbbd7b5, 0xbf60a8fb, 0x3e8fc864, 0xbf28e039, 0x3f0fc25e, 0xbeb69125, 
    0x3e0990fb, 0x3e4e2e2b, 0x3e84d501, 0xbf6287b9, 0x3cba8a34, 0xbea9bbb4, 0x3ea7ce30, 0xbe37fc9d, 
    0xbee78db1, 0xbf592b84, 0xbe530d44, 0xbf2d9532, 0x3f3a9155, 0x3e52685e, 0xbf250a9b, 0x3db25668, 
    0x3f03dd8f, 0xbfa501c7, 0xbf2e9af7, 0x3f01ec2c, 0xbfabe332, 0xbea1daca, 0x3ed69820, 0xbf08856e, 
    0x3ec0beed, 0x3ea33be0, 0x3e851c6e, 0xbee9bf64, 0xbecb496b, 0xbd7f2940, 0x3e4a7d02, 0x3ec09281, 
    0xbdb52b38, 0x3f473f38, 0x3eb94104, 0xbef1e609, 0xbe94075c, 0x3e1bd607, 0xbeb997e8, 0x3e07b38d, 
    0xbec04474, 0x3daff9d1, 0x3b918739, 0xbfd12bb1, 0xbe5f9c3c, 0xbf0d0452, 0xbf3258e8, 0xbe159bd9, 
    0x3f72e970, 0x3d8d7c16, 0xbf610606, 0x3ef966c0, 0xbf971684, 0xbecda22d, 0x3e5ac894, 0xbeb31a15, 
    0xbc95a325, 0xbf0a332f, 0x3ea50b85, 0x3e8679fb, 0x3f7b3b52, 0x3d1ba396, 0xbf05ce63, 0x3eb3a652, 
    0xbeda4ccb, 0x3e79272b, 0x3f15772d, 0xbe1f76b3, 0xbf41f304, 0xbec0146b, 0x3f3f3458, 0xbe8abb46, 
    0x3e38a08a, 0xbd953956, 0xbfa19d94, 0xbf5810c5, 0xbee81015, 0xbf4cfd06, 0xbf90566f, 0xbdae47f6, 
    0xbfd49e52, 0xbeb8314e, 0xbf3972d5, 0x3dd158f7, 0xbe9bccfa, 0x3f2779c6, 0xbf64f5e3, 0xbef18a48, 
    0x3d8d9555, 0x3ec51e6b, 0xbe139083, 0xbf2c90cd, 0x3cdd23fd, 0xbec001d1, 0x3f023ac3, 0x3ea6d665, 
    0x3e01a4ec, 0xbdc6e7fd, 0x3e9c5bde, 0xbdcdf5c1, 0x3eced80e, 0xbc5bc965, 0x3f44ca97, 0xbeb1dece, 
    0x3dcf3fa9, 0x3f0b64aa, 0xbf122be4, 0xbfb2dd12, 0xbfb6e6a9, 0xbf937007, 0xbe8ae3f9, 0xbf0bc917, 
    0xbf29c357, 0x3e9a6ca0, 0x3f137775, 0x3e89d354, 0xbec657a9, 0x3ee54cec, 0x3d4ffc49, 0xbea11436, 
    0x3ec42a9c, 0x3f5e7450, 0xbe7fa558, 0xbeabdc9d, 0xbea53e18, 0x3e788ef7, 0x3c5990be, 0x3eb6532e, 
    0xbea68d26, 0xbe0caad5, 0x3e76b15b, 0xbe4d12a9, 0x3f14f4a8, 0xbe97d18b, 0xbebd3a89, 0xbf810768, 
    0xbf3f7bdd, 0xbda3f6e5, 0xbe7a57c3, 0xbf75d9d5, 0xbe8c625a, 0xbd77f596, 0xbe8f847f, 0xbedc457b, 
    0xbecdc999, 0x3d081103, 0x3f11ef2a, 0x3ed76510, 0xbef25678, 0xbf130850, 0x3f2cd7eb, 0xbf118168, 
    0x3e7f64b7, 0x3e98df0f, 0xbf02adf9, 0xbf9a2180, 0xbf40ebb6, 0x3eecb5e3, 0xbf9f5d35, 0xbed25889, 
    0x3d2a6e9e, 0x3e46d5e7, 0x3eab19fb, 0xbf98efcc, 0xbeb86412, 0x3f2060d7, 0xbe677c77, 0x3ecfd660, 
    0xbf8b4330, 0x3ece1073, 0xbee28b19, 0xbfb0c633, 0x3e52e5a2, 0xbec1db66, 0xbe4e1db3, 0xbf575115, 
    0x3f0062f3, 0x3e84687d, 0xbeb039bf, 0xbef4a9b6, 0x3e1a4307, 0xbe1e7eed, 0xbf8fb1f4, 0xbfa4f424, 
    0xbf355462, 0xbeb97791, 0x3e16fa81, 0xbc21393e, 0x3f44c715, 0x3e035fa6, 0x3e8f13e3, 0x3eb675b1, 
    0x3e481db8, 0xbec17e15, 0x3f03e494, 0x3e9c7e94, 0xbe348eaf, 0xbd1735a6, 0xbf0bb42a, 0x3e1ca731, 
    0xbf3e08ff, 0xbebed9be, 0xbf8600df, 0xbf04c1fa, 0xbc8db289, 0x3ede63bb, 0xbf0cb6f5, 0x3e6e2b45, 
    0xbe784149, 0x3da96c8a, 0xbf6bfe77, 0x3f185eea, 0x3ee8318c, 0x3e498072, 0xbb0173df, 0xbf866d8f, 
    0x3ef65664, 0xbd8d40c5, 0x3e301ab9, 0xbf92ed34, 0xbe9ff28c, 0x3f0e7940, 0x3d1c6860, 0xbea46d17, 
    0xbefdd39f, 0x3a8fef8c, 0x3ebc3fb5, 0x3e9151b7, 0x3c2f4551, 0x3eba2ddd, 0xbf4da07c, 0xbf2a3002, 
    0xbf31750f, 0x3e984671, 0xbf2ca483, 0xbf3c7e57, 0xbf7073ec, 0xbebf978a, 0xbf396677, 0xbdcfbcb2, 
    0x3f19a157, 0xbbc118d1, 0xbeb83404, 0x3e7d4865, 0x3dc599f7, 0xbdbc3805, 0x3ecfc761, 0xbf59e28f, 
    0x3e89d4cb, 0x3eb1a909, 0xbf32d318, 0xbf40df76, 0xbd9fad18, 0x3ec4c0c1, 0xbf5dfc8d, 0x3e849942, 
    0xbf077498, 0x3f65b2dc, 0x3ef0878b, 0x3cdc540a, 0xbfb7eab0, 0x3f701710, 0xbf2c0feb, 0x3f616d2c, 
    0xbe361cb1, 0x3f25f338, 0xbf6878ab, 0xbe080801, 0x3e774f79, 0xbf84fcbb, 0xbedaabd1, 0xbd82deaf, 
    0x3e316974, 0x3f4c9bdf, 0xbee20de8, 0xbf39b668, 0xbdc812c3, 0xbf7af9c6, 0xbf8dfbf6, 0xbf7421be, 
    0xbf78b38a, 0x3df998e7, 0x3e6c9aec, 0x3e7de959, 0x3e7cb239, 0xbf16da37, 0xbfc05288, 0x3eed8599, 
    0x3e0231e7, 0xbdf8d950, 0x3c357263, 0xbf82a1b5, 0xbf98a0cf, 0xbf906d2f, 0x3f3e530f, 0xbec94f63, 
    0x3d916688, 0x3e1ddc66, 0x3eb49259, 0x3f52fc9d, 0xbebd88c5, 0xbede049e, 0x3eda1724, 0xbfa17b51, 
    0xbfbe487f, 0x3dceade9, 0xbf45d51e, 0xbf83e187, 0xbe1b8a20, 0xbe866995, 0xbed4a2e7, 0xbf05fa2a, 
    0x3e64713d, 0x3f5f2f83, 0xbeffdc19, 0xbe92bcf7, 0x3e84a84d, 0xbea160e0, 0xbf747ce8, 0x3edc67ad, 
    0x3e87bad3, 0xbf38888d, 0xbf84c8ef, 0xbf954610, 0xbf0136ae, 0xbf18f6be, 0xbf75e25d, 0xbf9c5762, 
    0x3ebfa7cd, 0xbeb3f2cf, 0xbd9f814d, 0xbeb8865e, 0x3e682e99, 0x3e93d75f, 0x3edaff80, 0x3db3dbe7, 
    0xbf9a815a, 0xbf1ea8aa, 0x3f3c33ac, 0xbf358ef9, 0x3ee7fefd, 0x3e330cec, 0x3f001470, 0xbe766e95, 
    0xbebd2a29, 0xbea5ba0b, 0x3bab670b, 0xbf2b94cf, 0xbf108630, 0xbf2066fc, 0x3e8f6358, 0x3cb4ce52, 
    0xbf847b9f, 0xbf599e5a, 0xbcfadbef, 0xbeb94aa3, 0xbe9278d2, 0xbf1764b2, 0xbf4abd94, 0xbeca3e2d, 
    0xbdebeaad, 0xbe5575a5, 0x3e4b512d, 0xbf13e624, 0xbec2f8f8, 0x3dabe648, 0x3f176fa9, 0x3e5e625c, 
    0xbfa66db7, 0xbf918ee6, 0xbfb24c87, 0xbf2b48f3, 0x3e769074, 0x3f0d1b16, 0x3e78295a, 0xbf209108, 
    0x3ec37b46, 0xbf2ce94f, 0xbf45a869, 0xbf686cce, 0xbe07bb94, 0x3ef59dd7, 0x3eed352e, 0x3efe4e41, 
    0xbde34792, 0xbf3e9344, 0x3f130aa1, 0xbe17cd39, 0x3e49a9df, 0xbe037f96, 0xbf948fc8, 0x3dbe7d4a, 
    0xbf93b065, 0x3e71f75d, 0x3f00f113, 0xbf35192b, 0x3cb26e4e, 0xbd9df821, 0xbcbd4334, 0x3dc6899f, 
    0xbe841ad1, 0x3e8cadb8, 0xbe2cabf9, 0xbe9b2073, 0xbde9c3f1, 0x3f0bb364, 0x3ea5b7eb, 0xbf952a94, 
    0x3f2c729c, 0xbed62318, 0xbf723b4a, 0xbf68bffb, 0x3f0ff79e, 0x3eefb975, 0xbebe3d66, 0x3ed0edc1, 
    0xbdb27f40, 0xbf501c81, 0x3da70012, 0xbf180c3c, 0x3e407966, 0xbfbf1da7, 0xbf91020b, 0xbf2f2b70, 
    0x3e482015, 0x3debd893, 0x3f1e64db, 0x3e9650bb, 0xbe8d7a0b, 0x3e9198df, 0xbf0d8402, 0xbed3b055, 
    0xbe0c0755, 0x3eba0674, 0xbe85946e, 0xbd4d19d1, 0xbf890174, 0xbfab3bcd, 0x3f211328, 0xbf7375ea, 
    0x3ec94dbe, 0xbe83df0b, 0x3eeee914, 0x3e78be10, 0x3f4d5c87, 0x3e6013aa, 0xbf6c91f4, 0x3eace394, 
    0x3eb6c7b0, 0xbe2e229f, 0xbe202676, 0x3eb4467e, 0x3ea5226f, 0xbdbf1290, 0x3e6756f9, 0xbe317bb6, 
    0x3dcbe584, 0xbf7cd204, 0xbcb85ecc, 0x3f48a511, 0xbec1874d, 0xbf657614, 0x3e6568a6, 0xbd86b9e7, 
    0xbed25c22, 0xbf620e24, 0x3ea8003a, 0xbdbe370d, 0xbd605758, 0xbdc6827d, 0x3e494557, 0x3e4be93a, 
    0x3f0a063b, 0xbe205d3c, 0xbf0df363, 0xbebdfafd, 0xbecc4d08, 0x3d9e6674, 0xbf5018d6, 0x3e403734, 
    0x3ed53939, 0xbe72e824, 0xbcc9a20d, 0xbd070ac4, 0x3f2886ba, 0xbec9eb63, 0xbc864cdc, 0xbe8c927c, 
    0xbcecb9eb, 0xbfb580d0, 0x3ec32ed8, 0xbe8ab9ee, 0xbf2242ab, 0xbf12d849, 0xbeaa8157, 0x3e2b7df8, 
    0xbfac8825, 0xbce3d79d, 0x3ee6bd00, 0x3e712f9e, 0x3de0adc4, 0xbe659a23, 0xbd1e2e74, 0xbe13acbf, 
    0x3e4bd6f4, 0x3e35ee0d, 0xbf56ee84, 0xbefd932d, 0x3f006813, 0x3f06d637, 0xbdfdc439, 0x3e19c4ae, 
    0x3e045de4, 0xbd316c02, 0x3ed74e5e, 0xbe7b18fc, 0xbdbf70e9, 0x3dd6f664, 0x3e390ce1, 0xbe306468, 
    0xbea269e7, 0xbf41c0c7, 0xbe5bf108, 0xbec0ee0b, 0xbf83f4f1, 0xbf78e1ae, 0xbf793f20, 0x3f809f17, 
    0xbe190b29, 0xbc9382a4, 0xbe851071, 0xbf211d97, 0xbe076773, 0x3f08fd95, 0xbf15621f, 0xbe8c5b67, 
    0xbf12a998, 0xbf4102d0, 0xbf25ce22, 0xbf495021, 0xbdf74ca4, 0xbd745dc8, 0xbec6439d, 0xbebd9b8b, 
    0x3ed52e0f, 0x3e1a5ce9, 0x3c3cda43, 0x3ed200ea, 0x3edea882, 0x3e0ed650, 0x3ef88be6, 0xbf59da77, 
    0xbf60e40c, 0xbf27d7c4, 0x3d98db07, 0xbeca88fe, 0xbf74d8d6, 0xbe9c12f1, 0x3f2daed0, 0xbe3f7bb1, 
    0x3f861ec3, 0x3eada28d, 0xbf1b9db3, 0xbf804cfb, 0xbfff2d05, 0xbf6210cc, 0x3da443e4, 0x3d884ca5, 
    0xbf39bb1b, 0xbf128fa9, 0xbe9272d1, 0x3f571320, 0x3ebe48e4, 0x3eb07c13, 0x3d498d06, 0x3f23bc1c, 
    0x3e5cafd0, 0x3a91b0d2, 0x3e9dd1ea, 0xbe0a94e4, 0x3db6bf08, 0x3ebd268a, 0xbceba177, 0xbf992243, 
    0xbffdea43, 0xbdc20c20, 0x3e08b92c, 0xbf5cff19, 0xbfd2a911, 0xbc5730b1, 0x3cbc3649, 0xbf825f23, 
    0xbe92b895, 0x3e35301c, 0xbf5f02a6, 0xbf3b6143, 0xbfb38ddd, 0xbe5f9230, 0x3e7a2efa, 0xbfed93dc, 
    0x3d4c79a0, 0xbe5cc438, 0x3eb4851f, 0xbf10a842, 0x3e8358b3, 0x3efaa674, 0x3ed9260b, 0x3e412bc7, 
    0x3d8cddff, 0xbe8bbfca, 0x3e2de735, 0xbe9d5c43, 0xbe7d278e, 0x3d160fe6, 0x3f4b3ee4, 0xbfbdd6d9, 
    0xbef026aa, 0xbf0debdb, 0xbc792fe4, 0xbe438a92, 0xbf97e414, 0x3d1aa382, 0x3e417717, 0xbe9c7367, 
    0xbf993f1d, 0xbf23d1e2, 0xbf65db1f, 0x3f27e925, 0xc001fcc5, 0xbef26375, 0xbf914c81, 0xbfa7965a, 
    0xbf2af98e, 0x3ecd4110, 0xbe851596, 0x3d749b5b, 0x3d9b5d75, 0xbd59340e, 0x3f4257fa, 0x3f76f1c9, 
    0xbfd4e9f6, 0x3ea823a2, 0xbf73d5d9, 0x3f3e8000, 0xbf61014c, 0xbf3af14b, 0xb9c6495a, 0xbe5c34a8, 
    0xbe1fc61a, 0xbe8c816d, 0xbec1936b, 0x3e874fa3, 0x3e2b187e, 0x3e5acd5a, 0x3f27d8fa, 0xbe30cbd4, 
    0x3f122228, 0xbfa7e42c, 0xbeec0840, 0x3f36549b, 0xbf7fd36c, 0xbf032b7e, 0x3f5a7767, 0x3f1b7237, 
    0x3e533161, 0xbe9ac47f, 0xbf40f17f, 0x3f885519, 0x3f5de2ca, 0xbe1786fe, 0xbdf52f3f, 0x3e912802, 
    0xbfb31780, 0x39f0ac48, 0xbf53c566, 0xbef7bdab, 0xbf8c7c1c, 0xbf293f92, 0x3f55c535, 0xbc980a90, 
    0xbf1d9c6d, 0x3e5c7018, 0xbd638718, 0x3f0a1e2e, 0x3ec711d7, 0x3e966651, 0x3d96f007, 0xbe355ce4, 
    0xbdbeccb9, 0xbf023045, 0xbf7cd8da, 0x3f0896ae, 0xbe802b88, 0xbe35b238, 0x3e47d7ea, 0xbd653eca, 
    0xbe0444d5, 0xbf74991a, 0xbe84880a, 0xbea6305f, 0x3f688363, 0x3c109485, 0xbe7928f3, 0xbd53d318, 
    0xbef9bc45, 0x3d04a9a6, 0x3e46eb61, 0xbda020dc, 0xbecc8a83, 0x38ff1da6, 0x3f4ee2cd, 0xbecf22dd, 
    0xbf2d32f6, 0x3e9a62c4, 0x3ea70e5c, 0x3e2a3c21, 0x3db01818, 0xbf00226a, 0x3ea4e0d7, 0x3f2f03d8, 
    0xbdcb6f5f, 0x3ebe0abe, 0xbfbcb127, 0x3db03c24, 0x3f04d1a8, 0x3eef9ef8, 0x3d27b65b, 0x3e22033c, 
    0xbf29547f, 0xbf930636, 0xbf5e2872, 0xbf3b180e, 0x3f615e7d, 0xbfb9dd1d, 0xbe7577fd, 0xbefa31ea, 
    0xbe60668b, 0xbddce042, 0xbdc7cde2, 0xbd80760f, 0xbd9618b9, 0x3ef9ee44, 0xbe8b41cd, 0xbdc151c5, 
    0x3d9fa4a6, 0xbea7d4db, 0xbeae3982, 0xbf1de678, 0x3e98170c, 0x3ef7dbce, 0x3ef95f52, 0xbe4d0f9f, 
    0x3ddcaae4, 0x3e993725, 0x3e78e261, 0x3ed3afc1, 0xbd7af9b9, 0xbeb36069, 0xbeb6518d, 0xbd63be0c, 
    0xbe2745d4, 0x3e597ff8, 0xbf3d4321, 0x3ebb2c4a, 0xbe5e10c1, 0x3ec5f595, 0x3f4a853a, 0x3e562163, 
    0xbc813e4e, 0x3da3b5e2, 0x3f79dbba, 0x3d4ac4b4, 0xbfcb73fc, 0x3e98d142, 0x3e75165e, 0xbda7f030, 
    0x3def9e82, 0x3e84d8b6, 0xbf241b26, 0x3eec47cc, 0x3e9aac48, 0x3f1c0518, 0x3cfd174b, 0xbe219326, 
    0x3ded88ce, 0x3f21b5b4, 0xbf7e0d74, 0x3eba6f39, 0x3e810671, 0x3d83e0cf, 0xbd1871d5, 0xbccf7209, 
    0x3eb3c724, 0x3e82ca8e, 0x3c65b39b, 0xbe288432, 0x3f05abce, 0x3ebf19ac, 0x3e9c5dd9, 0x3d8995ae, 
    0xbe57267f, 0xbe61d19a, 0x3c0b0de0, 0x3d4f3661, 0xbe699ba1, 0xbf5c5ed3, 0x3c1b212d, 0xbec04303, 
    0x3e243ffc, 0xbe37113a, 0x3d816714, 0x3e963950, 0xbc0f6af8, 0xbd3cbb59, 0x3df6663d, 0xbe13feec, 
    0xbeaa42c1, 0xbe255969, 0xbe5a039f, 0xba9dec36, 0x3e94ca58, 0xbe8822e4, 0x3dd9bb78, 0xbdd70c83, 
    0x3e89eda4, 0x3f092986, 0xbf196f06, 0xbcd782bd, 0xbefd8c44, 0x3ecc21de, 0x3eba73f9, 0x3edd1668
};

static const uint32_t _k40[] = {
    0xbdf185d4, 0xbd57c6a1, 0x3ced22e4, 0xbb37a841, 0xbe3ca7a2, 0x3e2751cd, 0xbd9e308f, 0x3bf44906, 
    0xbd8433ff, 0xbdc67821, 0x3dfad006, 0x3d624bc0, 0xbc95c104, 0xbdfd11e3, 0xbbde0ae6, 0x3c4830fe, 
    0xbe0400b3, 0xbe2626ef, 0xbe78cd2a, 0x3d025f4e, 0x3cc095e7, 0x3eaa0e13, 0x3eaf0737, 0x3c9b2825, 
    0xbe2c4e88, 0xbdd0e0f5, 0x3e7be072, 0x3e5acd16, 0xbe8a2d1d, 0xbdb19f39, 0x3e1ad7cd, 0xbcc04598, 
    0xbe1a52fc, 0x3dcd921d, 0xbd7ef280, 0xbe1dc00e, 0x3dd5f35c, 0x3ddf4a35, 0x3b635c8f, 0x3e2583be, 
    0xbc3f28b0, 0xbed3b4b4, 0xbe316c41, 0xbdee0a70, 0x3d9690e6, 0xbe5e06c4, 0xbe4182ed, 0x3d83777b, 
    0xbdf97e74, 0xbe3e06d5, 0xbe5b4f48, 0x3e2706b5, 0xbdc41758, 0x3ee6c002, 0x3efce414, 0xbcc39446, 
    0xbdfa48d8, 0xbe4658be, 0x3e4d242a, 0xbcbbfde9, 0xbe4bdb03, 0xbe5e4b02, 0x3c8736b4, 0xbde44e05, 
    0x3bec0568, 0xbebce028, 0xbdb9eb17, 0xbd48a4f6, 0x3ab33493, 0x3db4f49f, 0x3e754c18, 0x3e426a16, 
    0x3b5686d9, 0x3de05835, 0xbe1a5d42, 0xbdc3b350, 0x3eaf0d98, 0xbe81ed4c, 0xbd8ba609, 0xbe97d0fd, 
    0xbda04a57, 0xbe4b6889, 0xbe33dc33, 0x3e406ffd, 0xbd980315, 0x3f0eaa74, 0x3e8336f4, 0x3de3d773, 
    0xbe162ae2, 0xbd0bf38f, 0x3e013771, 0x3e87383c, 0xbd509d58, 0xbeb21c99, 0x3e544a3e, 0xbd8e0af6, 
    0xbd1b2a74, 0xbe13e7ac, 0x3e48218c, 0xbecc403f, 0x3e85f3a4, 0x3cfb51d4, 0xbe1f62b4, 0x3d2fe686, 
    0xbd6bad75, 0x3f0c59b4, 0xbe89f409, 0x3e4b108e, 0x3e02db4e, 0x3e1fb654, 0xbd3660a8, 0xbb5008f8, 
    0xbde7dfab, 0xbdbe3a3e, 0xbe8d895b, 0x3eb18a14, 0xbdac0cc9, 0x3d72e335, 0x3e09f406, 0xbee33257, 
    0xbe42b252, 0x3d1806f9, 0xbe8dc1b4, 0xbebc36d4, 0x3e215aaf, 0x3dc419f6, 0xbda38e6f, 0x3dac72b6, 
    0xbda074fb, 0xbd11fbed, 0xbe05c8de, 0xbd943ff3, 0x3ed6b8ba, 0xbed33c6e, 0xbeb27567, 0xbd94a316, 
    0x3cf73c92, 0x3c81b22f, 0xbe576ae6, 0xbbf1b70f, 0xbcb7a790, 0x3e55f6fd, 0xbe6d33de, 0x3e04dc43, 
    0xbead81fe, 0x3ebf3b95, 0xbe49bf1c, 0xbca5d7ba, 0x3dff836f, 0xbd3930c8, 0xbdc2857f, 0xbe7862c9, 
    0xbde071a3, 0xbe8312f3, 0xbe83f1fc, 0xbcc7db7c, 0x3d8ab364, 0x3d9f6d41, 0xbea536dc, 0xbd85b141, 
    0x3f0c966b, 0x3e39042c, 0x3e61cb54, 0xbdaccbaf, 0xbd964c3c, 0xbedf7f30, 0xbeb73efe, 0xbcb41592, 
    0xbcae2d8b, 0xbc0291aa, 0x3d41d5ce, 0xbe2efb24, 0x3e072342, 0xbd04f8ab, 0x3e25255c, 0xbd84351e, 
    0xbd9f193b, 0x3e8b18b5, 0xbd167370, 0x3e0f94c6, 0x3e8c7200, 0xbdebf26f, 0x3e23622f, 0xbe59abb9, 
    0xbe81a18f, 0xbda24f2d, 0xbdf23054, 0xbe73930f, 0x3e08e34d, 0x3ea6b875, 0xbed9f4d4, 0x3e841faa, 
    0xbea28707, 0x3e664cf6, 0x3e190501, 0xbce4dc3a, 0x3e8fbccc, 0x3e83d1e4, 0x3df2794c, 0xbd19ec00, 
    0xb9f81400, 0xbe6fe150, 0x3e054063, 0x3c9182a0, 0x3e1aa4d1, 0x3db8b496, 0xbd97d5c5, 0x3d644b55, 
    0x3e044b4a, 0xbde68f63, 0x3cd6c714, 0x3da58ff7, 0x3d6db19d, 0x3e18477c, 0xbd90cc15, 0x3e198dbd, 
    0x3c21ab1c, 0x3e40fcf1, 0x3e9d4000, 0xbe529ca6, 0x3c61342e, 0xbd3c996a, 0x3eb3cbe4, 0x3cc6d18e, 
    0x3c75b83b, 0x3e226f6d, 0xbd14fcfe, 0xbeb6adbb, 0x3e61f842, 0x3d1625c7, 0x3dfd583d, 0xbc8ae88c, 
    0xbcc19e73, 0x3da98030, 0x3ddbe955, 0xbdb94e65, 0xbd1ee01a, 0xbe087ffe, 0xbdbbe8f0, 0x3caa7d58, 
    0x3e270143, 0xbe4e73ea, 0x3e3ec1b5, 0xbe6d395c, 0x3cdbc9e1, 0x3dbdb7f1, 0xbdb2e970, 0x3d45875c, 
    0x3e0d5caa, 0x3e4b3f0d, 0x3ea8a792, 0xbe6d9d7c, 0xbd5fc98a, 0x3e87ad7f, 0x3e88097b, 0x3e9d26c4, 
    0xbee6250a, 0x3dfbccf5, 0x3e0e5f5f, 0x3d561000, 0xbdfe87a3, 0x3ea5f942, 0x3e796672, 0x3dbf4094, 
    0xbde5d8e7, 0xbdc6f014, 0xbe21216b, 0xbe233fb3, 0xbd92e86c, 0x3e4d37b6, 0x3e4d5238, 0x3e1865fe, 
    0xbdd246e8, 0xbe1c27b5, 0xbe65babb, 0x3e051475, 0x3dad0009, 0x3e25ba9e, 0x3caa169b, 0x3e4d1070, 
    0x3e3ed74d, 0x3e89716f, 0x3f230342, 0xbea94de4, 0xbe023cbc, 0x3e956c8d, 0x3e389535, 0xbd96efa2, 
    0x3d803844, 0x3dfbdc49, 0xbe208f69, 0x3e842473, 0x3cb1412f, 0x3c82673b, 0x3dee2a8b, 0xbd84cee1, 
    0x3cdd97bc, 0x3ec5d49c, 0xbe3deaea, 0xbda996a8, 0x3d080fea, 0xbd1140bd, 0xbcad4ba8, 0xbd89c83d, 
    0x3e9c8750, 0xbe3ec68d, 0x3d328a98, 0x3dfce940, 0xbd7329ca, 0xbe4af89c, 0x3d228b0d, 0x3e99f560, 
    0x3e31df10, 0x3dae2050, 0xbb3b2711, 0x3e73990e, 0xbe7723dd, 0xbe0196d5, 0x3d98d823, 0xbc8581a9, 
    0xbe2bbdaf, 0x3c344959, 0xbe70204f, 0x3e6bf13b, 0x3d7ee411, 0xbd9406e8, 0x3d58c9fb, 0xbd15eed7, 
    0xbcde8230, 0xbe02c3b9, 0xbe154d49, 0xbd931c1a, 0xbd524a26, 0xbd260c99, 0xbbc0bbe3, 0x3cdc60b2, 
    0x3e18978a, 0xbe546f87, 0xbd8b7bbb, 0x3d2553bf, 0xbd9da9b6, 0xbe05ecbf, 0x3e049cf7, 0xbd53d300, 
    0x3e5adef4, 0xbd341800, 0xbdd11e97, 0x3d803e4c, 0x3da5f707, 0x3d55c823, 0x3bee4df6, 0x3d5f1a99, 
    0x3b34a9dc, 0xbd903cfc, 0xbe8fa048, 0x3e9203f7, 0x3ba60fdb, 0x3bd73d71, 0xbd7df866, 0xbc822fb9, 
    0x3d2d9110, 0x3e257316, 0xbd8f02d9, 0xbd9f3a56, 0xbd93d96b, 0xbe22ac11, 0xbd1cd41b, 0xbd7eaea3, 
    0xbd665f85, 0xbe1ddc06, 0xbd34f49f, 0x3d9225d6, 0xbe398aeb, 0xbd65ecf4, 0x3e8d6295, 0x3e5193de, 
    0x3e59455c, 0x3dcdc377, 0xbd2a747d, 0x3c875cdc, 0xbc3969ee, 0xbd8b4667, 0x3d264133, 0xbdeecbcf, 
    0x3ed324cd, 0x3d6e8523, 0x3d17cb29, 0xbd258878, 0x3e7e8185, 0x3e17baca, 0x3dcde4cc, 0x3e04efd3, 
    0xbd61696e, 0xbe15ac81, 0x3d3bce9e, 0xbd540ab6, 0x3cc74edd, 0x3d2abaa4, 0xbe9f8c75, 0xbe2c235b, 
    0x3e2eae7c, 0x3e80cde6, 0x3d7c926e, 0x3e013c13, 0x3d1921ea, 0x3d37d8d9, 0xbc1a36ab, 0x3d866759, 
    0x3e130054, 0xbc5c5ec8, 0x3f54efa5, 0xbd0cf240, 0xbd4dd154, 0xbe3edb8d, 0xbe56ac47, 0xbcc35eb7, 
    0x3d2a592c, 0x3d17809c, 0x3cc88b15, 0xbce1270d, 0x3ddc4333, 0x3d7ea62f, 0x3c6cc2a6, 0x3b7174a5, 
    0x3cf1f3cc, 0x3dafe88f, 0xbd2571f5, 0x3c846eac, 0xbd00fd1b, 0x3e0aaa9d, 0xbd7a9967, 0x3de7fb7b, 
    0xbd37c8a0, 0x3e9df1cf, 0xbe099d66, 0xbd6fddab, 0xbc80e7c8, 0xbdf33b6d, 0x3d5a0cbd, 0xbd59f6b1, 
    0x3e2f2c7b, 0x3d3b0514, 0x3d507759, 0xbdc90ea9, 0xbda79781, 0xbe0c3047, 0xbdef6f8e, 0x3e654d56, 
    0x3eb16817, 0x3d6592ab, 0x3e1f5bf7, 0x3d145f70, 0x3dc39675, 0xbbd75d7f, 0x3d35c445, 0x3e19c8dd, 
    0x3c134bc0, 0x3e540125, 0xbcbfbf47, 0x3c604b65, 0x3df0f1b3, 0xbd760baa, 0xbeab4aca, 0xbe143cfc, 
    0xbd78ed22, 0x3e27a2c0, 0xbe08434a, 0x3e71d2c7, 0x3ab62c6d, 0x3c3bc8ef, 0x3cb23cc8, 0xbc8c8157, 
    0x3ea10188, 0xbc04cb56, 0x3efa5515, 0xbe24075e, 0xbe042feb, 0xbd2b223f, 0x3c47fa31, 0xbda96aee, 
    0x3f0babe2, 0xbe8750bb, 0xbdc2c051, 0x3d003229, 0x3e892dfc, 0xbe30e2cd, 0x3e15676a, 0xbda1457f, 
    0x3dbb5a30, 0x3efceb40, 0x3ce88d46, 0x3db4aaae, 0x3d888043, 0x3e7a453d, 0x3d027e5e, 0xbee7f8bf, 
    0xbdda3048, 0x3d4bfea7, 0xbebb12ef, 0x3eb4ce2a, 0x3d0f5d79, 0xbb609335, 0x3f17a856, 0xbac6a900, 
    0x3f277eb4, 0xbede462a, 0x3d0062ce, 0x3d613078, 0x3e83eb9d, 0xbe32be78, 0x3d6e83ee, 0x3e06b98e, 
    0xbc9e9aff, 0xbe4e373c, 0xbe37c437, 0x3e2bacfe, 0x3ea64538, 0xbe428ecb, 0x3e09672d, 0xbe9f51a1, 
    0x3e26d72e, 0x3ecd169a, 0x3ccca5ec, 0x3d73a0fd, 0x3d8673f3, 0x3d4d689e, 0xbefac0ef, 0xbeb66150, 
    0xbd9f4fe0, 0xbe350c95, 0xbeb62ff5, 0x3e0ec29a, 0xbca20c44, 0xbea14216, 0x3eb126c8, 0xbe05f1af, 
    0x3d9e36a3, 0xbf1b3b68, 0x3db9fb1b, 0xbd6d8078, 0x3e01d5ec, 0xbee12893, 0x3bff268a, 0xbd780e35, 
    0x3bb6fb9e, 0xbde656b2, 0x3aa13210, 0x3e051b14, 0xbcf49e66, 0xbe752aa5, 0x3de94db7, 0x3bb90ea0, 
    0xbdb61a24, 0x3e829fbd, 0xbd29841b, 0xbd8277ae, 0x3d907909, 0xbd54a83b, 0xbdb214df, 0xbf0a15b0, 
    0xbb9c1b29, 0xbdd48a9c, 0xbd233cc7, 0x3e13be99, 0x3dec6754, 0xbda4ac30, 0x3daafff4, 0xbe926e45, 
    0x3e920fb5, 0xbe8c12a8, 0x3e7b8b18, 0x3b336356, 0x3e57b021, 0xbeedf275, 0x3e07e1fa, 0xbe2e5f0e, 
    0xbe326b44, 0x3ec5968d, 0x3e146317, 0xbe4eaf7a, 0xbd719dd7, 0xbdc2a3a3, 0x3e0217a1, 0xbe155d1c, 
    0x3dac4cc7, 0x3e1e4e21, 0x3d8be5e1, 0xbd21a389, 0x3c14cf40, 0xbe807e39, 0x3cbc956a, 0xbdee3ca3, 
    0x3ec0fc84, 0xbe2ee8bb, 0x3ea1fbe4, 0x3e148c70, 0xbdd17d62, 0xbdd2a29a, 0xbed93869, 0xbe2d0f29, 
    0xbcf7c999, 0x3bae4507, 0x3e81faac, 0xbe81ea9b, 0xbd3b27bc, 0x3e8d8e07, 0x3f1a1c00, 0x3de7ba79, 
    0xbe776d02, 0x3d07f0ac, 0x3e9fa263, 0xbea8bd19, 0xbe0a6ff6, 0x3d174f13, 0xbbee49c1, 0xbd2a4737, 
    0xbcb59389, 0xbd41f908, 0xbea75343, 0xbd8d1351, 0x3d9e87d1, 0xbcf1a1b4, 0x3ba35df2, 0x3dabde56, 
    0xbe82b1a6, 0x3e1b3c75, 0xbd2b7542, 0x3e8bcd3d, 0xbe2dbfba, 0xbe86da0d, 0xbe744e1a, 0xbe46c5ae, 
    0xbd9dc78d, 0xbe12d6ce, 0xbd371291, 0xbeba35be, 0xbe6b1f19, 0xbd1641d7, 0x3ec3aca6, 0xbd8a3299, 
    0x3d81d74b, 0x3ea406db, 0xbdedd9ba, 0x3e52ad52, 0xbdfc1cca, 0x3e7b6103, 0x3d645f67, 0x3e7d4e38, 
    0x3dbf99ca, 0xbecd1ec4, 0xbdcb1496, 0x3cb2f90e, 0x3e9335ee, 0x3e75e7f2, 0xbd8269f1, 0xbde9509b, 
    0xbf24cfff, 0x3ca28661, 0x3d54359b, 0x3d6331b0, 0x3d91c1ee, 0xbe0ac93a, 0x3e2dbded, 0xbebf3c46, 
    0xbe7434e5, 0x3dc57c85, 0xbea755e1, 0xbe3482aa, 0xbdb2ae35, 0xbddcd691, 0x3ef65649, 0xbdffe961, 
    0xbe8731eb, 0x3e303814, 0x3e4423d0, 0xbe04a29a, 0xbe618d98, 0x3da6c6eb, 0x3b110733, 0xbc920468, 
    0x3dc221c3, 0xbd8f3d11, 0x3d8934fe, 0x3da39293, 0x3d580f31, 0x3f0e904b, 0x3ee3d593, 0x3d427a67, 
    0xbde4de4f, 0x3d80bc90, 0xbe2bfa59, 0x3db7a15a, 0xbe42460a, 0x3dd149e9, 0x3d1f6764, 0xbe5203b8, 
    0x3d2cd9fa, 0xbd3aa54a, 0xbd324a5d, 0xbdf31a9d, 0x3e0ee4c7, 0x3e0872f2, 0x3e5fdd53, 0xbdae65ca, 
    0xbe04474b, 0xbd87c095, 0x3d5f9cf8, 0xbd95dc25, 0x3c80bddd, 0xbd799f4f, 0xbdd2998a, 0xbe134587, 
    0xbac63c78, 0xbdc6b4c6, 0xbdd2433a, 0x3ea645de, 0x3d5bfc40, 0x3f0ed8b8, 0x3be93539, 0x3e6bada7, 
    0x3e0fc6b5, 0xbd96f1ee, 0xbd3c928f, 0x3d978c01, 0xbc50e5b9, 0xbe12680d, 0xbd435947, 0x3e496b48, 
    0xbe34a36f, 0xbdfed54a, 0x3e6a7c94, 0xbdb3378e, 0xbe10474d, 0x3e56d6ec, 0x3d406754, 0x3d34c74f, 
    0x3d58cdca, 0x3e9c9f43, 0xbd9dfc4a, 0x3d1e5e57, 0xbd1fb328, 0x3e0ad770, 0x3e111f9c, 0x3cbb4cc8, 
    0x3c8960e8, 0xbcaf254a, 0xbe834cca, 0x3e0d2777, 0xbd22f7e1, 0x3f219efc, 0x3d86744c, 0x3e6abd5f, 
    0x3eb50b59, 0xbd50c735, 0xbd8dd6f8, 0xbd074604, 0xbde24cd0, 0xbe596375, 0xba362a3e, 0x3dfaa99b, 
    0x3dc91cd7, 0x3aa19abe, 0x3e874d65, 0xbdd9cf79, 0xbc40154b, 0x3eda9994, 0xbe3f9353, 0xbbfebed0, 
    0xbde33eaa, 0xbd473947, 0x3e51cc80, 0xbe6194a0, 0x3d92d8ac, 0xbde8ecc0, 0x3eedf492, 0x3edfb958, 
    0xbd462c9b, 0xbe3a51a9, 0x3e16c0e8, 0x3c254c56, 0x3e475824, 0x3d6c0c08, 0xbe88749b, 0xbd878227, 
    0x3e358b21, 0xbb089aa1, 0xbd03e99b, 0x3dd469ec, 0x3e16cdf9, 0xbdf2dfef, 0x3ee79d52, 0x3b229253, 
    0x3e743f96, 0xbe0bd7be, 0xbe4baac8, 0x3eb03dee, 0xbe8a4bd9, 0xbe51e0c6, 0x3e1f5475, 0x3d7c6620, 
    0xbc9798e7, 0xbe50c152, 0x3d42de65, 0x3d85934b, 0x3e28b364, 0xbd367e20, 0x3eef3482, 0x3eb35fac, 
    0x3beb531e, 0x3d1b3ad2, 0x3ce2c4e9, 0x3d9256e4, 0x3ba50071, 0xbd7a44c8, 0xbeb16044, 0x3dfd9c40, 
    0xbda1371c, 0xbd7a42b0, 0xbe509956, 0x3d1e5a6a, 0x3e695144, 0xbe1dbe79, 0x3e9650c5, 0x3cce12d3, 
    0xbd8625fe, 0xbdb9fd40, 0xbd040f7b, 0x3c90f8b6, 0x3dd20299, 0xbe5c9db7, 0x3e9a84dd, 0xbcaaee62, 
    0x3e7f4390, 0xbd929c96, 0x3e0b5974, 0x3c64bc34, 0x3d152fee, 0x3e4dcd95, 0x3e95c460, 0x3de0b55d, 
    0x3d670838, 0x3eb16912, 0xbe42a0be, 0x3d6ae72a, 0x3d63b7e4, 0xbeb2c0ba, 0xbe65d265, 0xbd541e82, 
    0x3e2a4c41, 0xbc98d4a5, 0xbdea5b8b, 0x3ddd47cb, 0xbdb0b21c, 0xbddbc3f1, 0xbe23a496, 0xbe1d5a75, 
    0x3ed6a6d4, 0xbdeac23f, 0x3eb9f777, 0x3e1d2072, 0xbdfd08a0, 0xbf20eef1, 0x3e4ae250, 0xbe177842, 
    0x3d5c8753, 0xbea41096, 0xbde36e33, 0xbe9cc99d, 0x3d28567e, 0x3e413fec, 0xbc766359, 0xbe02a0f6, 
    0xbcdefe6e, 0x3efdbce3, 0x3e507f07, 0xbdd82bf1, 0x3e14e741, 0x3ca72792, 0x3dd17090, 0xbebc9586, 
    0x3e621153, 0x3d69f952, 0x3d4d2fe1, 0x3dc7341e, 0x3eac8e08, 0xbd040a1a, 0xbda579e6, 0x3e353cc6, 
    0xbe407ede, 0xbe92d440, 0x3d165184, 0xbc1794b7, 0xbda52448, 0xbe855130, 0xbe3e7035, 0x3d59af31, 
    0xbd18d31a, 0xbe92dea9, 0x3e0c030d, 0xbdd93d21, 0xbc170331, 0x3e5bea93, 0xbe18d167, 0x3db36110, 
    0x3dcd67f8, 0xbe0b9857, 0x3cad3f18, 0xbe50e350, 0xbe264d67, 0x3dfb95f1, 0x3d8a750f, 0xbd935033, 
    0x3ceac942, 0xbca2a0c5, 0x3d995203, 0xbd7d1d2d, 0x3ddbcb95, 0x3d6c0673, 0xbd0b3fd0, 0xbde0b5e3, 
    0xbdb31c3a, 0xbe5b7ccf, 0xbe86da34, 0x3dddcdc4, 0xbd9be5b4, 0xbe101c42, 0xbdcab610, 0x3e2262d2, 
    0x3e061a3f, 0xbea70b2f, 0xbe196217, 0xbec5898d, 0xbddf3fbf, 0x3d885aa4, 0xbc24339d, 0xbb6f8984, 
    0x3d8e8a2e, 0xbe1ebaaf, 0x3d98456f, 0xbeaf823d, 0x37a61ba0, 0x3d0fc364, 0x3e12b818, 0xbe43be22, 
    0x3e2c6867, 0x3de7e63a, 0x3d40ec36, 0xbe492632, 0x3dcfbdc9, 0xbe7f8cbe, 0xbaa7fbe4, 0x3d8c4ae0, 
    0xbe2772f6, 0xbe5a1749, 0xbe1de7b1, 0x3cad5bd9, 0x3d57902d, 0xbe3acc21, 0xbec96162, 0xbdb8877b, 
    0xbe2bf29d, 0x3d357d71, 0x3e6a11c8, 0xbeabfbd7, 0x3e33182a, 0x3d744b71, 0x3e533330, 0x3e3fa93b, 
    0x3d97ea8d, 0xbe9a93d5, 0x3e95a2a4, 0x3de4916c, 0x3d8bb450, 0xbde6e407, 0xbecc78e7, 0xbebb15a0, 
    0xbc940564, 0xbe2df982, 0xbd92c39c, 0xbe833c69, 0x3e0deaef, 0x3e41be00, 0xbc4615b7, 0xbe700934, 
    0xbe58ebf0, 0xbe406219, 0xbe0c205b, 0xbe37c218, 0x3d3d2901, 0x3c8555f8, 0x3eb663b9, 0xbd5c6e98, 
    0xbea6da41, 0xbdfe9afa, 0x3ebd66c7, 0xbe91c548, 0xbd99a600, 0x3e5290e2, 0x3d85b018, 0x3dd06a14, 
    0xbbeaf717, 0xbe8b8f86, 0xbdd40f9d, 0xbd7b3e01, 0xbe007605, 0x3e2ace5f, 0xbe5a813b, 0xbdaa66b4, 
    0xbe22449f, 0xbe3bd17f, 0xbd9e97f5, 0xbe2261b7, 0x3e7c1e15, 0x3d34f72b, 0xbe586f46, 0x3e7ee12f, 
    0xbe84dd50, 0xbb16764e, 0x3ea369a7, 0x3dac61d8, 0x3cdfc747, 0x3ce9581f, 0x3e72d7be, 0x3e1e3c59, 
    0xbeda4021, 0x3e85e40f, 0x3f075591, 0xbe5cfcd6, 0xbd9e1e4f, 0x3d8a8bbd, 0x3d5a40fc, 0x3f02567c, 
    0x3da72bbc, 0x3d6e3aee, 0xbe907588, 0xbec0afcf, 0x3e810248, 0x3e04ea1e, 0xbc8b391c, 0xbe5209e2, 
    0xbe1d0369, 0xbe0ad340, 0x3c761acf, 0x3ecac243, 0x3eeadc93, 0x3d3f4a17, 0xbdcc1680, 0xba91c2cd, 
    0xbde797af, 0x3e1743b2, 0xbd851b0e, 0x3e637cc0, 0x3e61af8c, 0xbe76fbd2, 0x3e5f9cdd, 0x3d822ff1, 
    0x3d83b845, 0x3c8b8939, 0xbd39005f, 0x39d0b7ef, 0x3ce3c131, 0x3d9aaa0d, 0x3e1d8e86, 0x3e179cd6, 
    0xbdd1b7a5, 0xbe27ab51, 0x3dc788d3, 0xbcf59bb5, 0x3e46681f, 0x3ea03038, 0x3e81fcc4, 0xbe32e00b, 
    0xbd13dc2b, 0xbe8947b3, 0xbdddb8b7, 0x3c348987, 0x3e82ca81, 0x3e7a1800, 0x3e9174be, 0xbe0703d3, 
    0xbe00b23e, 0xbddb74d2, 0xbcf1b824, 0x3da908f4, 0x3ce6382d, 0x3ea84765, 0x3d00b804, 0xbde5f603, 
    0xbe60e2e1, 0xbd85aeb6, 0xbe230c0a, 0x3d9f5a90, 0x3e19e1cd, 0x3d53112a, 0x3e53c671, 0xbc5c93ab, 
    0xbd633021, 0x3c82259b, 0xbc4b2edd, 0xbe905787, 0xbd4d9501, 0x3e5ad119, 0x3e48232e, 0xbd5fcc7a, 
    0xbcded343, 0xbe317a1d, 0xbd884341, 0xbb7fcf47, 0x3e2ce0aa, 0xbc164357, 0x3e877e2a, 0x3d38bbb4, 
    0x3be9e16f, 0xbdccc02d, 0x3e941cf8, 0xbc8ed52e, 0x3c3b9414, 0xbddb889e, 0x3d562cac, 0x3d1fba86, 
    0xbdc203f9, 0xbd3e2e6e, 0xbe036633, 0x3c66813b, 0xbc87ea94, 0x3d0ec8e5, 0x3de1e40c, 0x3deb8e4a, 
    0x3d2ad573, 0xbd96dfdb, 0xbd20356a, 0xbd998f0d, 0x3cdc077e, 0x3dd5cccb, 0x3e247b78, 0x3d31fd1c, 
    0x3e0d9e54, 0xbe7e68ac, 0xbd296219, 0xbb36b132, 0x3d523bc2, 0x3da5de67, 0x3e464842, 0xbd88357e, 
    0xbc6ae34a, 0xbe6f779a, 0x3d3b0ab9, 0xbd09d25b, 0x3d6c3ae9, 0x3d8b2de9, 0x3da8afe3, 0xbd2374bb, 
    0xbcbc7ace, 0xbc3bdeed, 0x3b9af86d, 0xbe380e14, 0x3e190e95, 0x3d3ee99e, 0x3b3da967, 0x3da396bc, 
    0x3d922c1f, 0xbdebfa09, 0x3d7b76f9, 0xbd18ba5d, 0x3e3b8671, 0xbd09608e, 0xbe73df35, 0x3e4b9796, 
    0xbdca079b, 0xbdd9be5a, 0xbc7e2498, 0xbe102350, 0x3dfd90a5, 0x3dc7014e, 0x3e732974, 0xbe1a9a9a, 
    0xbe3c5b83, 0xbe708075, 0xbd7f651a, 0xbe696ebf, 0x3e407f1d, 0x3e0d9eee, 0xbe1d4c6c, 0x3be40fba, 
    0x3cfa1660, 0x3c62b8b9, 0x3c3a2d95, 0xbe18e0ae, 0x3d85dbac, 0x3e20dba4, 0xbe20976d, 0x3d43d057, 
    0x3c1d9f2c, 0x3d3cc511, 0xbdfb419b, 0x3c6a5b70, 0x3db90e47, 0xbdec31e8, 0x3d732080, 0x3e127d29, 
    0xbde0eff8, 0xbaec07bf, 0x3b705412, 0xbd3019a5, 0x3d508ba2, 0x3e4c7fea, 0xbd807d8b, 0x3d1aba6a, 
    0xbe549fe0, 0xbdfc84f9, 0x3ebce43d, 0xbc58f811, 0x3dbd7115, 0xbd2d629a, 0xbdddb2fd, 0x3de21340, 
    0x3ea9ea72, 0x3e1ae09d, 0x3bd5763a, 0x3c15530a, 0xbd9bb925, 0x3df752ea, 0x3d259bbb, 0x3e5cfe1e, 
    0xbcbd3d31, 0xbe2bb852, 0x3cfa209f, 0xbd9004cd, 0x3e56c685, 0xbc43eb78, 0x3dd045a1, 0xbca1a5d5, 
    0x3dbd53c2, 0xbdee7e7e, 0xbde252c4, 0x3d55c0d2, 0x3c86d78e, 0x3e11dfdc, 0x3e9f5978, 0xbd94923f, 
    0xbe7ee415, 0xbde5079e, 0xbd6e4784, 0xbd95f604, 0xbca25eb2, 0x3e4c0480, 0xbc071729, 0xbe301f2a, 
    0xbe22c7e9, 0x3d9cf331, 0xbdebed09, 0x3e358880, 0xbcfc606d, 0x3de6ad07, 0xbe598c17, 0xbd8ae5e8, 
    0xbcc13cfa, 0xbdd46c0a, 0xbe3c4904, 0xbc060a03, 0xbe44e62e, 0x3e4685b8, 0x3d150f3c, 0x3eccf685, 
    0x3d6c33ae, 0x3e886ab2, 0xbe99e146, 0xbc2137c4, 0x3c03a238, 0xbd81987f, 0x3e0b0c22, 0x3e878097, 
    0x3e3cd049, 0x3df91f3f, 0x3f069396, 0xbe22e3d8, 0xbe2d1f2f, 0x3eab1a1c, 0xbe7284a8, 0x3e78c5ec, 
    0xbe8b5e87, 0x3e083b8d, 0xbde8c638, 0xbdb7fcb6, 0xbd0a633c, 0xbdca49d4, 0xbdd31dab, 0x3e2decab, 
    0xbddb026f, 0xbdf99b03, 0xbe64ba3b, 0xbc8dfd32, 0x3dd2858a, 0x3d2f1189, 0xbe734642, 0x3e4b803c, 
    0x3e351af4, 0xbde5ef1f, 0xbe1f1b51, 0x3e0d44e6, 0xbb58b29c, 0x3e444338, 0x3c42c9c9, 0x3e5a9b8f, 
    0xbd7847f0, 0x3e0defcf, 0x3ebee4e3, 0xbec2c469, 0xbe8171c7, 0x3e2010b9, 0xbd2f422d, 0xbe22171f, 
    0xbe95080c, 0x3d9a520f, 0xbe042252, 0xbdcb14b6, 0x3e871244, 0x3e736015, 0xbe34b1e3, 0xbe2a505a, 
    0xbd94ba12, 0x3d324264, 0xbe0a6929, 0xbd1e3374, 0xbde3f360, 0xbc83be21, 0xbe88a17b, 0x3e9729c2, 
    0x3e3080ab, 0x3b2d93cd, 0xbe1aa8f0, 0xbd42faf9, 0x3dec37cc, 0xbd42bf80, 0x3d2ca698, 0x3b6909b6, 
    0xbe4972b7, 0xbe76a623, 0xbe588656, 0xbeaa5485, 0xbe31f8f0, 0x3eaf2acb, 0xbc92f3d6, 0x3e69ff15, 
    0xbc9c20f0, 0xbe11b86d, 0x3ba14278, 0xbe71ad1e, 0xbd7df2a2, 0xbe5592d1, 0xbe860fde, 0xbc5691f8, 
    0xba8a3e95, 0x3f1d3b2f, 0x3e33a7fd, 0x3e2add9f, 0x3dab211d, 0x3df18b9d, 0x3e170371, 0xbdbab80d, 
    0x3ec0428a, 0x3ca7c0dd, 0x3e91c3b1, 0xbd137fcf, 0xbc6ad49e, 0x3b67e101, 0xbd0ac18d, 0x3e0c953a, 
    0xbc98bf7f, 0x3c48f5e2, 0xbddb3506, 0x3daf75f7, 0xbbee09d7, 0x3e731898, 0xbe2e0ce2, 0xbd47d694, 
    0xbe106c46, 0x3d36ae57, 0x3d45410a, 0x3e5089da, 0xbe26b47a, 0x3ce6117f, 0x3e3b9533, 0xbd816526, 
    0xbba7c2a4, 0xbc2b0229, 0xbd894032, 0xbdac3799, 0x3d1eddeb, 0x3e3bdfb5, 0x3e17c049, 0x3e08ac4d, 
    0xbe0412d1, 0x3d8a46e4, 0x3eb97343, 0x3acbfd0c, 0xbd16778b, 0xbd064ce2, 0xbdd2bc0d, 0x3db35120, 
    0x3e046e88, 0x3de29aef, 0xbe8db44f, 0xba4dde9a, 0xbe10ede6, 0x3d808127, 0x3e4c8785, 0x3d63beeb, 
    0x3e547c16, 0x3e284271, 0xbcdcfa2e, 0x3de6b5cf, 0xbe24843e, 0x3e544eee, 0xbc82f626, 0xbc735fe2, 
    0x3c93f513, 0x3e13913e, 0xbcc9fbbd, 0xbe59c5ae, 0xbd12e401, 0xbcdd790c, 0x3ea9c267, 0xbc51d872, 
    0xbe20ab69, 0x3e38761c, 0x3e6f2024, 0xbe5da2ba, 0xbc5fc474, 0xbe786921, 0xbe45ff58, 0xbcdf530c, 
    0x3d374640, 0x3e154f5f, 0xbda7e86f, 0xbd2a1745, 0xbdd1446f, 0xbe0324b7, 0x3ec06d44, 0x3d96f389, 
    0x3e41b2af, 0x3e3e45a3, 0x3eb09aae, 0x3da4fcfb, 0xbd424b90, 0xbe87405c, 0x3caf4ab7, 0x3cab29e3, 
    0x3d8b18fd, 0x3da8d106, 0xbd54130c, 0x3e3067c5, 0x3e8874f1, 0x3f1c1b68, 0x3ea6c109, 0xbdaa5f78, 
    0xbe079dd4, 0x3ebb0325, 0xbe99eae8, 0x3c272e1b, 0xbd8c6362, 0x3e9dfea2, 0xbe0ce5dc, 0xbc73ad9a, 
    0xbd8a0f80, 0xbe596f5e, 0x3f5f6e87, 0xbe87920e, 0x3d54997a, 0xbeb6ab70, 0xbdf8b7c7, 0xbe10ab51, 
    0x3d181722, 0x3b14b7d0, 0xbe5ad362, 0x3d2d14bd, 0x3e1a619d, 0xbe901d9e, 0xbe48fcd2, 0xbc8a523e, 
    0x3d31d52f, 0xbd94ef91, 0xbe490b7f, 0x3e0077d5, 0x3e345ca3, 0x3f25965c, 0xbd291254, 0xbdedb42b, 
    0xbd2aae68, 0x3d121be8, 0xbd248494, 0xbe0ce55d, 0xbca8c97e, 0xbe215221, 0x3e3bb806, 0x3e85af29, 
    0xbd57f474, 0xbe9fd281, 0xbe5bc884, 0xbe714c20, 0xbe894af0, 0xbdff1cc8, 0xbe229946, 0xbd03087c, 
    0x3d9ab358, 0x3c17292c, 0x3e9ee69e, 0x3cf7f21f, 0xbccd4256, 0xbd502306, 0xbe293880, 0x3e9b7923, 
    0xbd51f015, 0x3ee0a23f, 0xbd22a130, 0xbdc47851, 0x3dfabaf8, 0x3f0de71a, 0x3d319b56, 0xbe28a8f0, 
    0xbccffeea, 0x3def712f, 0xbe0bb683, 0x3cd75150, 0x3ded71c3, 0xbe3d89e8, 0xbd1da1b9, 0x3d86efb4, 
    0xbcebe53d, 0xbe9405a1, 0x3e709599, 0xbeacfab0, 0xbcee9fe8, 0x3d878901, 0x3d7a2cae, 0xbe25679a, 
    0xbdbb11be, 0xbc84f8e2, 0x3e6a0687, 0xbd25e19f, 0xbd3a794f, 0x3dd61dbf, 0xbb926b7a, 0x3d86ec21, 
    0x3c0c6a9e, 0xbe586191, 0x3e9bdbc7, 0x3e126521, 0x3dd9343b, 0x3eb5f9d6, 0x3e236746, 0x3d4b2654, 
    0x3df88a52, 0x3e917c62, 0x3d0a6f67, 0xbe4259b0, 0x3e29b60e, 0x3d11b9a3, 0xbc32e1ff, 0x3d483ed4, 
    0x3dc1f7a5, 0xbe21d418, 0xbdffdc01, 0x3d33e28c, 0xbd1ef391, 0x3d279a72, 0x3c79789f, 0x3d0a9055, 
    0xbdfc45d0, 0xbc64115f, 0x3c82714f, 0xbd497456, 0x3d97b9df, 0x3da387d1, 0xbd4cacde, 0xbd6a37dd, 
    0x3ca33dc8, 0x3d3f66ad, 0x3eb469c9, 0x3e20adad, 0x3da9f6c3, 0x3e431e1d, 0xbddae036, 0xbce3d529, 
    0x3dc52b34, 0x3df65693, 0xbde5e9af, 0xbd70443e, 0x3e0243cf, 0xbde6c8a8, 0x3e0f8020, 0x3e1f7f02, 
    0x3e283039, 0x3d1e9d38, 0xbd3818ee, 0x3e620fae, 0x3da1ae66, 0x3d9210fa, 0x3e0a621d, 0xbca8a37d, 
    0xbd002aa1, 0x3dbb4ba6, 0x3dca7e69, 0xbd97c773, 0xbdcc2950, 0xbc7f4bb6, 0xbde319d9, 0xbcdf7f0b, 
    0x3c42f3f5, 0xbdccad36, 0x3ea4da9a, 0xbd115261, 0x3c6b7140, 0x3ea43b65, 0xbdb06667, 0xbe0ffa75, 
    0xbe0b99ae, 0x3d867354, 0x3d4cc83a, 0xbc641755, 0x3e6ccbbb, 0xbddf233d, 0x3dd25270, 0xbe59637e, 
    0x3ca0fa37, 0xbe09a7d3, 0xbe856795, 0x3e860c23, 0x3e164ac4, 0x3d5aa72b, 0x3e8bc64d, 0x3d7aa12d, 
    0xbdbcd2d7, 0x3d0352fa, 0xbdc6e76c, 0xbe2b2651, 0x3e855118, 0xbe360ced, 0xbd691b35, 0x3e1da7fa, 
    0x3daf257e, 0x3e92c8de, 0x3e7bd606, 0x3be6824f, 0x3d082ab7, 0xbe2a3652, 0xbe3dfc6f, 0x3d649dd2, 
    0x3ec08c16, 0xbdba78d0, 0x3eafc9fd, 0xbd723632, 0xbdb98bda, 0x3da20e9a, 0xbd691e78, 0x3d0d6eed, 
    0x3df59ac6, 0xbd9287ac, 0x3e565086, 0xbe441831, 0x3e5ea4e8, 0xbea71b91, 0x3e7467af, 0x3c6b7d66, 
    0x3c724628, 0x3cfcd3d7, 0xbdbb8dcb, 0xbe0517c0, 0x3bf25fa8, 0xbdb9ee67, 0x3d8ac862, 0xbdfd5875, 
    0xbdd75a45, 0xbdbb8ec7, 0xbdc249d6, 0xbd733edc, 0xbbca421d, 0x3e172caf, 0xbdb670bd, 0x3d4dab7a, 
    0xbe8b1828, 0x3c8b5db3, 0x3ebc9568, 0x3d907536, 0x3e1ad304, 0x3db11464, 0xbe007f4e, 0xbe875d32, 
    0xbde503c4, 0xbdee37b9, 0xbd875e6d, 0xbe864dea, 0x3e040bec, 0x3e5bbb0b, 0x3df9343f, 0x3c900281, 
    0x3d11d300, 0x3de8dfd2, 0xbd9deeab, 0xbd453a9f, 0x3d8a56d6, 0x3da19ff7, 0x3c2a59fb, 0xbe46deef, 
    0x3d9551ef, 0xbe839610, 0x3e8570af, 0x3bb49e2d, 0xbd57b9f4, 0xbd876d66, 0x3e311610, 0x3e279711, 
    0xbf03decb, 0x3dc5b933, 0x3eb016d1, 0xbc076a05, 0x3dfad0b6, 0x3c95b596, 0x3e3d718d, 0xbe527951, 
    0x3e12bb55, 0x3d4d9ef4, 0xbdef7e79, 0xbe57271e, 0x3e164924, 0x3e29c1a3, 0x3f05447c, 0xbdcaa351, 
    0xbdae0635, 0x3dc1002d, 0x3d790d26, 0xbe539c4e, 0x3d7f786b, 0xbeb0c198, 0xbc7d892c, 0x3d5e768c, 
    0xb930aad6, 0x3e58c066, 0xbe0f9773, 0xbcfa2c89, 0x3e5cb0a3, 0xbdcacec2, 0x3da7f3b6, 0xbeb4461d, 
    0xbe738d36, 0xbd8a77de, 0x3d3ad352, 0x3d647e22, 0x3c411eb4, 0x3e3a3203, 0xbe1aac22, 0xbc3203d6, 
    0xbe3a16ed, 0x3e5e664b, 0x3e28010c, 0x3cda9c3d, 0xbbdec765, 0xbd1a474b, 0xbe423b73, 0xbd050587, 
    0xbed4981e, 0xbbdd8048, 0x3e455120, 0xbe36a8e3, 0x3d4f576f, 0xbde9e3c9, 0xbe95cddd, 0xbd2f9171, 
    0xbd28d73c, 0xbe4bbd45, 0xbe612240, 0xbcda6da9, 0xbde931e7, 0x3d44de81, 0x3e7f864a, 0xbe320d06, 
    0xbe4bb47f, 0xbc015e7e, 0x3c948808, 0xbcbf4898, 0x3c9e6ee0, 0xbd1dd8f2, 0x3d269a13, 0x3d6eaac7, 
    0xbe001fda, 0xbcba7b93, 0xbe66891e, 0x3e9b3815, 0xbeb55fcb, 0x3defe6f0, 0xbe81317a, 0x3e1d7ceb, 
    0xbdb32f5b, 0xbdb72041, 0x3e4cce02, 0xbe6a1458, 0x3e1ca550, 0x3def46fa, 0xbe8687d3, 0xbe0dfd17, 
    0x3d53b4a9, 0x3f06f527, 0xbe310867, 0x3bde6d83, 0xbe45ea2d, 0x3e0c966c, 0x3dc583ec, 0xbea21b92, 
    0xbeb1fa0d, 0x3e7a0eb3, 0xbd45d552, 0x3e3eb889, 0x3eaa2f28, 0xbdfa642d, 0xbdc859e5, 0x3d57583b, 
    0xbdb953ba, 0x3e2012a2, 0xbd3676e0, 0x3e9d8491, 0xbc262a34, 0x3e4c449b, 0xbe346851, 0x3e3d03e1, 
    0x3e862aff, 0x3e889c61, 0xbd816562, 0x3e198311, 0xbd9ea3ee, 0x3c75956a, 0xbde61836, 0x3d549617, 
    0xbd85cb72, 0x3eac3c18, 0xbea8b2b4, 0xbe943e84, 0xbdffbabb, 0xbe8a40d6, 0xbe354e89, 0x3e033237, 
    0x3cadf3fd, 0x3d8a82d3, 0xbcb500e5, 0x3e094aa5, 0xbe6fcbc5, 0xbc93c12c, 0xbd8aa747, 0x3dcbcd49, 
    0xbd3fe4ea, 0x3e04dd06, 0x3e8a7344, 0xbe392282, 0xbe1180af, 0xbcef35c6, 0xbcbf9540, 0xbe16d7bb, 
    0x3cfb71a5, 0xbdaa90d0, 0xbe0af851, 0x3d98103f, 0xb9d53cc7, 0xbd2a99f4, 0xbeac1da7, 0x3c2f3968, 
    0xbc56ac94, 0xbe21f397, 0xbe41b275, 0xbd9b47bc, 0xbe1b6de0, 0xbe61165b, 0xbda21766, 0x3e4e0442, 
    0xbe64b55b, 0x3dbec56f, 0xbdbd5720, 0xbbec3c4e, 0x3bb2b04f, 0x3cf86e9f, 0xbd770bb1, 0xbe20a2d6, 
    0x3d276b02, 0x3c9d6b62, 0x3ea00442, 0xbd9ad332, 0xbd8161f7, 0x3e34af57, 0x3da26542, 0x3e1c915a, 
    0x3e87ce96, 0x3d95a35f, 0xbd07374f, 0x3e52d639, 0x3e2f9953, 0xbde2d92c, 0xbe9145ee, 0x3e49e223, 
    0x3b4f402c, 0x3e96adfa, 0xbdaeb5cc, 0x3be72533, 0xbcd5dad4, 0xbe82fdee, 0xbe699206, 0x3e18568f, 
    0xbe0a4d92, 0xbde8e8f3, 0x3d6fac1d, 0x3e02caf9, 0xbd48b59d, 0x3e0b4e12, 0xbd097717, 0x3cc83415, 
    0xbdb62756, 0x3e3881cd, 0x3e0d8f17, 0xbefd03f6, 0x3da76e99, 0x3e45a181, 0x37d88499, 0xbd637af9, 
    0x3e9c8275, 0x3d1c682c, 0x3e81f430, 0x3e2060e5, 0xbd8abafb, 0xbe2d89c2, 0xbc8b021b, 0x3e0820c3, 
    0xbd1f001b, 0xbe260c3a, 0x3c8edadb, 0x3d8ac02a, 0x3ea4df9b, 0xbd19ed23, 0x3e7ef5ef, 0x3e26eea1, 
    0xbd8f88c0, 0x3ec75179, 0xbe71b15a, 0x3cce55f1, 0xbe0d7e29, 0xbbca8421, 0xbd2c06bb, 0x3e3f9451, 
    0xbded64a6, 0x3d4d4e55, 0x3f08b7c4, 0x3d9f2f40, 0xbe921550, 0xbe4031b6, 0xbe4f9961, 0xbe2c0798, 
    0x3e62338d, 0x3dbad54d, 0x3d869a55, 0x3e647c5b, 0x3d863e7b, 0xbe35b6d1, 0xbd19a3d6, 0xbde41108, 
    0xbd477452, 0xb7f2f5b5, 0x3e0bb279, 0x3c8cf73e, 0x3ea40a72, 0xbd750804, 0xbd49ed9c, 0x3ee270f2, 
    0x3d76a2f4, 0x3e3679e2, 0xbe2a9309, 0xbda163d5, 0x3d1b2554, 0xbd25114e, 0x3e0f5d69, 0x3eb26e59, 
    0xbe431715, 0xbc2d9c05, 0x3e1b3cc7, 0xbc7a722a, 0xbd44600c, 0x3dd20a89, 0xbe87f12b, 0x3d789fc5, 
    0x3f0d70c5, 0x3e362a26, 0x3d39ddf5, 0x3e545e55, 0xbdfc74ab, 0xbdfa2ef7, 0x3cb98e73, 0x3e87a2f4, 
    0xbc1e8044, 0x3dc2f80b, 0x3d426ee9, 0xbe088c5c, 0x3aa56424, 0x3e8d5b0f, 0x3dafb1d0, 0x3e6b9a2d, 
    0x3dbfe46c, 0x3e122a8e, 0x3d3d4394, 0x3b73bf12, 0x3d0f8b2c, 0xbe292162, 0xbbfe4d32, 0xbdd2650b, 
    0xbe851f0b, 0xbe139997, 0x3e3c4301, 0x3d4bae87, 0xbe22b6d3, 0x3e75a363, 0xbcaaeaf2, 0xbe63d6e4, 
    0xbd8590eb, 0xbd0258a3, 0x3c9578b9, 0x3db2701d, 0xbe691f9f, 0xbe8b62dd, 0x3c8212c1, 0xbe0562c3, 
    0xbd1fd0a7, 0x3b1903dd, 0xbe0ee6aa, 0xbd5aaed3, 0xbd909349, 0x3deea6ab, 0x3dbb06f1, 0x3e0ef1e7, 
    0x3de3465d, 0x3e023265, 0x3d0c4d4c, 0x3cf78dfd, 0x3d939d96, 0xbd9927c1, 0x3cb0f5f1, 0x3e6e458a, 
    0x3d827fa0, 0x3e13a436, 0xbd48824f, 0x3e8b8d52, 0x3d4ab18b, 0xbe4046aa, 0x3c36c0a6, 0xbd078a2f, 
    0x3d64e0c5, 0x3d05d504, 0x3c5eacc1, 0x3d0f578e, 0xbdaecdba, 0xbe424bf0, 0x3df12a1e, 0xbd99e818, 
    0xbd2fa397, 0x3af04ffb, 0x3cfb635f, 0xbd1b8767, 0xbdce18ae, 0x3d69debe, 0x3e6e3301, 0x3c6e4575, 
    0x3d01f0cc, 0x3e783b66, 0xbdf8a0eb, 0xbc64b6b2, 0x3c0411aa, 0xbe3270a3, 0xbe047e53, 0x3e1b2ccc, 
    0x3ea67579, 0x3e0c9bc9, 0xbd58d2d9, 0x3e9252f8, 0x3ce1d6a0, 0xbe559992, 0x3d185197, 0x3d94df57, 
    0x3db7dc04, 0x3d1815aa, 0xbd2a64ee, 0xbc02d5c4, 0x3cb5fba4, 0xbeb9b8c7, 0x3db0de51, 0xbde3279e, 
    0x3d53bb85, 0xbeb0185c, 0x3e10d495, 0xbd63c529, 0x3d9dac63, 0x3d15a5fe, 0x3d9ab93f, 0x3d3a18bc, 
    0x3dba8f9a, 0x3e3c9dfd, 0xbd9d4395, 0xbddc766d, 0xbca8cc0b, 0xbde688b6, 0xbe39ac32, 0x3e74744a, 
    0x3e7ef9f0, 0x3e74bae6, 0xbcef4540, 0x3e9e7907, 0x3ddc4b98, 0xbe0ef96c, 0x3c19d14c, 0x3d76f275, 
    0xbdeedab4, 0xbe16a756, 0x3e17e012, 0x3d2051bb, 0x3d2766b0, 0x3d8897e3, 0x3d75a897, 0x3c20b328, 
    0xbd8bf666, 0xbdb103b3, 0x3e0e3d30, 0x3e4aad91, 0x3e2a87e8, 0xbd9f6349, 0xbbb438fb, 0x3cd06589, 
    0x3d1d1d4f, 0x3e702c02, 0xbde49f83, 0x3dbc8a21, 0x3e00926d, 0xbdedd386, 0x3e1ce1c3, 0x3e21477b, 
    0xbe5317a9, 0x3d4c28a3, 0xbea31c13, 0x3e641112, 0x3d89c07f, 0x3e9018cc, 0x3d8fdab4, 0xbd3fd52d, 
    0x3ee01e8a, 0xbcf380df, 0x3e12bc94, 0x3db1bf66, 0x3e431cd9, 0xbe15bf10, 0x3df19543, 0xbd9e1de7, 
    0x3c8bcc0e, 0xbd17e1ad, 0xbdf6201b, 0x3d624fd8, 0x3cafb97f, 0xbe06b222, 0x3ea1e4e7, 0x3eeb002a, 
    0xbce68f0a, 0x3ef8d25b, 0xbd3bbd8b, 0x3dceaa18, 0xbd71fef6, 0xbe7ce4ca, 0xbbef56e7, 0x3e49536a, 
    0xbe10e25f, 0xbbf83fab, 0xbc9a8b1b, 0x3e3e61c2, 0x3d1f656b, 0x3d4b9e1d, 0xbc23b4b8, 0xbe3e693c, 
    0x3efc77bf, 0xbcf9d6b3, 0x3e0c4624, 0xbdaaf4a9, 0x3e487e8e, 0xbe4e3253, 0x3c73c597, 0xbe0a33bf, 
    0xbdb10d14, 0xbdc4939c, 0xbe8beafa, 0x3e2a3dc7, 0x3da5d8a6, 0xbe1404b4, 0xbbd568b2, 0x3f012bd3, 
    0x3d1612e3, 0x3ea10a30, 0x3e1026dd, 0x3c91ba8e, 0xbd706b70, 0x3c0dcd3e, 0xbdd73fd0, 0xbe148f3f, 
    0xbdd8fd34, 0xbe5dd029, 0x3d9e95c2, 0x3e22d379, 0x3e55eb75, 0x3db64e2a, 0xbe5c08ba, 0xbe112e7a, 
    0xbdb7f401, 0xbdd8d4c3, 0xbe081b55, 0xbeb7dd16, 0xbe41750a, 0xbca23d35, 0xbd63618c, 0xbd02c327, 
    0x3cb5b405, 0x3d337c00, 0x3cb6c4b0, 0x3daf5c5e, 0x3e0a002b, 0x3d20f2fb, 0x3e74d38c, 0x3e12f243, 
    0x3e1e0e3a, 0x3dc379cc, 0xbdf4ad05, 0x3e7448aa, 0xbe3743c3, 0x3e63f8b4, 0xbdda36a7, 0x3e38bd09, 
    0xbe962205, 0xbe975818, 0x3eb2cb25, 0xbe81766e, 0xbdd12b09, 0xbe1077cd, 0xbe17ce80, 0xbd8c0fe7, 
    0x3dd87848, 0x3e223868, 0x3e10f17a, 0xbdaa6b17, 0xbdf38c0e, 0xbd702d66, 0xbd9976d6, 0x3da90f76, 
    0xbda20f86, 0xbe9d8605, 0xbd2e5b8c, 0xbe445a48, 0x3dac6742, 0x3ccef5c6, 0x3d919fd0, 0xbd79c72a, 
    0x3eb13af8, 0xbdb91944, 0xbe89b1ec, 0xbd9d5748, 0xbe0cdaf8, 0x3e8a9d42, 0xbe0a9309, 0x3f060ee7, 
    0xbe08b319, 0xbe961630, 0x3ddfce84, 0xbe801d78, 0xbe409a65, 0xbe05a6b2, 0x3db3509c, 0xbe4e1ca6, 
    0xbd12a2d7, 0xbda3f107, 0xbcc331d1, 0xbd94a896, 0xbdd21fa4, 0x3e04babb, 0xbd819886, 0xbdaf04d7, 
    0xbcce6870, 0xbdaeadd3, 0x3db59ca4, 0xbe719445, 0x3ce74dcc, 0x3e16a533, 0xbbff965c, 0xbd7467f0, 
    0x3eaca1a9, 0xbd60f64d, 0xbe5f3436, 0xbd5731e9, 0x3dac4f3f, 0x3e048164, 0xbd3a5764, 0x3ebbbd12, 
    0xbe30685c, 0xbc7f01f9, 0xbe31265b, 0xbc31498b, 0x3dd649a0, 0xbbd27e7f, 0x3d93e967, 0xbe4393d1, 
    0x3ea711cc, 0xbe15fdb5, 0xbcf68c5b, 0xbdabc72a, 0xbbdc7997, 0x3d2e9495, 0x3e01d92f, 0x3f191c8c, 
    0x3c01d48d, 0xbe805bb3, 0x3de74a72, 0xbd281496, 0xbd692c91, 0xbe5d8874, 0xbf117948, 0xbdf0ea86, 
    0x3d788c6f, 0x3e084ff0, 0xbc3f957c, 0x3e12895e, 0x3e6bdad5, 0x3bacda35, 0x3e93f625, 0x3dd20828, 
    0xbe1dfd99, 0xbc5a0aac, 0x3ed2cc7d, 0x3dc2fe13, 0xbd1ff584, 0xbb4e14a3, 0x3e81160f, 0x3c9937e7, 
    0x3ecc5306, 0xbe15e0e1, 0xbd50cb85, 0xbd90abd4, 0xbdd13d02, 0x3e2fc41e, 0x3e3b157a, 0x3dc64fbd, 
    0x3d393656, 0x3da7332f, 0xbc9dc4e2, 0x3e960997, 0xbc687940, 0xbea02264, 0xbe46d0ea, 0xbb8d20a7, 
    0xbe8431a6, 0x3ec8efc7, 0xbe1a3ae9, 0x3d952e7c, 0xbda2e4ba, 0xbe0f34f7, 0x3dbe5425, 0x3e2bf354, 
    0xbdad89f9, 0xbe05d8aa, 0x3d7e2edd, 0x3e88fcbe, 0xbe6e5458, 0xbea9e4eb, 0x3e5b312a, 0x3bb510c2, 
    0x3f048386, 0x3ce88c48, 0x3bf52618, 0x3e07a1ed, 0x3d820a43, 0x3bd3c9e8, 0x3e428be8, 0x3ea9f08e, 
    0xbd23af0d, 0xbd534ae4, 0xbdd16cde, 0x3d5f35ec, 0x3e6d3103, 0xbe37d223, 0xbe7d37bf, 0xbe22d632, 
    0x3d49f595, 0x3d9d046a, 0xbd399358, 0x3e48c7cf, 0xbc157278, 0xbe0de2f9, 0xbdecde0e, 0xbd376a91, 
    0xbd8ecdc3, 0xbdf2b508, 0x3dc22b69, 0x3ec5bf60, 0xbb8a86fc, 0xbf23ff46, 0x3def90d3, 0xbe946e32, 
    0xbd0bbc31, 0x3de64d04, 0x3cc92ff7, 0xbe2d3efd, 0x39a728b0, 0xbe95af96, 0x3de5c367, 0x3d2f423e, 
    0x3db1589c, 0x3e844ec4, 0xbe5b0435, 0x3dead4e0, 0x3e487524, 0xbe4c0673, 0x3e732b0a, 0xbde0001a, 
    0x3ed39e48, 0x3e24661a, 0xbe147e26, 0x3e6a5ab9, 0xbec0641d, 0xbe367b0f, 0xbdd2d009, 0xbddfbe0f, 
    0xbd855ac9, 0xbe39e46e, 0xbd80aa93, 0x3da1c913, 0xbeadcb89, 0x3e48e607, 0xbe4596e5, 0xbebc2361, 
    0x3cb3666a, 0x3d401fbb, 0xbcac9d47, 0x3e8d2f63, 0x3de52e35, 0xbe4facca, 0xbe9520c4, 0x3e7bcb1f, 
    0xbd3f0616, 0xbe81ac06, 0xbe226af5, 0xbc88f2ad, 0x3e13d3e7, 0x3cf99828, 0x3dd67643, 0xbc8df0b2, 
    0xbe4d7f7b, 0xbd893275, 0xbdd55877, 0x3e70b234, 0xbe134a6e, 0xbdd57733, 0x3e9f3827, 0xbe23ba2c, 
    0xbe771024, 0x3daae044, 0xbd7c4879, 0x3e68e4b1, 0xbe371088, 0x3d83fb48, 0xbe85f57e, 0xbe956293, 
    0xbe0c0b1d, 0x3cec1a91, 0x3d6b3666, 0x3e9da12f, 0x3d72cc2a, 0xbe9457d6, 0x3bee9b83, 0x3dcd7521, 
    0xbd901a13, 0xbda9f3ef, 0xbd982dd3, 0x3d5c800d, 0x3d033fc7, 0xbe171a21, 0x3dd801f0, 0x3e72ae91, 
    0xbdfb59ab, 0xbe04459d, 0x3e33e5ee, 0x3e59e51f, 0xbdebb857, 0x3a37e480, 0xbe1ccd5d, 0xbe5b8f2e, 
    0xbec22751, 0x3e51963c, 0xbe2f32ef, 0x3e1e8c09, 0xbe9a4dad, 0x3e7a0778, 0x3dcb2072, 0xbd182530, 
    0x3e240fd2, 0xbe4a5a8d, 0xbde65300, 0xbdc523b7, 0x3e6c8d43, 0x3d829260, 0xbceb2c9d, 0x3d07f4f0, 
    0xbdde71fa, 0x3e3c3a43, 0x3d18b9e9, 0x3c5f5259, 0x3e417f84, 0x3e95f9c2, 0x3de4b7fc, 0xbee30a22, 
    0xbe8fb23d, 0xbe108503, 0xbed85a24, 0x3e037ae5, 0x3d7fb4e9, 0x3f13bd40, 0xbe07512e, 0x3e739b04, 
    0xbe33848c, 0xbe804491, 0x3d27c0b0, 0xbdd30037, 0xbd1a55a8, 0xbf0669c5, 0xbe792db9, 0x3daf796c, 
    0x3e3e998e, 0x3da1bb4e, 0xbe9b0be2, 0xbe7913c9, 0x3e7664e6, 0xbe0df200, 0xbd6abb39, 0x3d8952a8, 
    0x3d44ea43, 0xbe40191a, 0xbecdb31e, 0xbe23854d, 0x3dafff7f, 0x3e714e7c, 0x3e15f011, 0xbe405868, 
    0x3e02c457, 0xbdf35835, 0xbe084e90, 0x3d9dfbd8, 0xbd5126f2, 0x3dc0a1de, 0x3ce8d509, 0xbdbb4df7, 
    0x3c38c968, 0xbe4c46f9, 0x3ea0b90b, 0xbe4d789c, 0xbdad247e, 0xbc59d5a3, 0xbe917684, 0xbe21a89c, 
    0x3e83fd64, 0x3cab0d38, 0xbe9ff6a6, 0xbd8579c8, 0x3e6c80ac, 0xbe8d5fea, 0xbd743cc5, 0xbd1287d3, 
    0xbe1faa11, 0x3dbc5847, 0xbbf89ffb, 0xbe91b93a, 0x3d76aaa3, 0x3e457003, 0x3e603144, 0xbd1a7f48, 
    0x3de9ef82, 0xbdda6870, 0xbe8bc361, 0x3bde45bf, 0xbda286e4, 0x3ea6a12a, 0x3e55a1fb, 0x3e4bbb16, 
    0xbe17d2df, 0xbe9972ce, 0xbd3fc628, 0xbe029db8, 0x3d856f2a, 0xbc9b15c4, 0xbdb750de, 0xbebad81c, 
    0xbd5cba0d, 0xbe406144, 0x3c60cb86, 0xbd4bf39a, 0xbcf57fd3, 0x3e131a6e, 0x3e45bddc, 0x3dfbdd9c, 
    0xbd7b7909, 0xbdd16f55, 0x3d89d0ea, 0x3d1a30d6, 0x3e37e0e2, 0x3e1762d3, 0x3e319c5e, 0xbda64c85, 
    0xbe018c77, 0x3db41a8c, 0xbe501eea, 0x3c252ced, 0x3e9a1da2, 0x3e1afc28, 0xbcf3f979, 0xbd4afcc2, 
    0xbe94e3c1, 0xbe0e1fc0, 0xbe65d637, 0xbeb11f52, 0x3e4629eb, 0x3eb9470f, 0xbd790ad4, 0xbe017493, 
    0xbe5839f8, 0xbe4cadc0, 0x3ea20172, 0xbdcb9a91, 0x3d0bdf53, 0x3e2e3fda, 0x3de0218a, 0xbd8711d6, 
    0xbd3422fc, 0xbe46fcba, 0xbde4b1c4, 0xbd11b590, 0x3ddc6f1d, 0xbe00f42f, 0x3cd2b1e2, 0x3d8a3c42, 
    0xbe02c73f, 0x3e003653, 0xbb591865, 0x3e06fc52, 0x3e746368, 0x3d93a132, 0xbdd30f10, 0xbe53e7d5, 
    0xbcd36de3, 0xbdd05b9f, 0xbd65079e, 0x3caf34b8, 0x3e8b7875, 0x3ea15898, 0xbded841b, 0x3c900112, 
    0xbd9f6a7e, 0xbdd4eae0, 0x3e4b0378, 0xbe2085ea, 0x3cb357c9, 0x3e964e57, 0x3d86984c, 0xbdd5e086, 
    0xbb56418e, 0xbdf4d904, 0xbe9555a5, 0x3ba4f269, 0x3e23c314, 0xbd0ab65d, 0xbd97ce49, 0x3dc98ffa, 
    0xbdfe5c87, 0x3db08403, 0x3df31dc1, 0x3e5006e8, 0x3e09b395, 0x3cf5c378, 0x3c967be5, 0xbe273dab, 
    0x3c1d80ec, 0xbc4b3c77, 0x3df803d0, 0x3e9983b4, 0x3ef71e06, 0x3ec2c299, 0x3d5d36b6, 0x3da5d237, 
    0xbdf802d8, 0x3e86cb22, 0x3da7cd41, 0xbc635b17, 0x3c61c09a, 0xbcbe00b1, 0xbd2b28f2, 0xbe632088, 
    0x3d337d5b, 0xbd18815b, 0x3dd882cb, 0x3e5fd416, 0x3dc50ffb, 0x3d4a3558, 0x3db464f9, 0xbd572f38, 
    0x3e52aa58, 0x3e0c2c56, 0xbde2c347, 0x3e2bd99e, 0x3d7a370a, 0x3d13cad9, 0xbe29452a, 0x3e3828e0, 
    0xbd986bce, 0xbdcc3544, 0x3ea7dd7e, 0xbe3d7b43, 0xbe1c23b2, 0xbd2d7029, 0x3e88250f, 0x3ca7f21d, 
    0xbe501116, 0x3f1bdb06, 0xbd0c0d2a, 0xbdca1c9a, 0xbccf3960, 0xbd84f6cb, 0xbd4ec5e4, 0x3dc84562, 
    0xbc88f183, 0xbdbbbdbf, 0x3d0a4773, 0xbe4ea799, 0x3e89bf0d, 0x3e03e732, 0xbb9a61c0, 0xbdcbe82c, 
    0x3d8bb72b, 0xbdba78b5, 0xbdb6c70a, 0x3df0dabb, 0xbd9d22b1, 0xbe2a76a5, 0xbcdcfef8, 0x3ecc8622, 
    0xbd8cfb3b, 0xbdd91abb, 0x3eec40f3, 0xbddf4ddb, 0xbe56356f, 0xbdb804e6, 0x3d4dfea1, 0xbe2da837, 
    0xbe0e5ef2, 0x3c506f9a, 0xbe56f1a3, 0x3d49db1c, 0x3d91eddf, 0x3a4c2220, 0x3c6b9ad5, 0xbe043624, 
    0x3ca62324, 0xbe6060f7, 0xbe35f042, 0xbe290451, 0xbe170ae0, 0x3cb63004, 0xbd81fd3d, 0x3d294070, 
    0xbde78719, 0xbe86d483, 0xbe4cfc27, 0xbd5448b5, 0xbe14dbba, 0xbd75af3f, 0xbe10bd90, 0x3e59d9f6, 
    0x3e700218, 0x3c4e15ad, 0x3db04788, 0xbe51b7fb, 0xbe4be78a, 0x3d8b86a9, 0x3dfecb2a, 0x3c09b927, 
    0x3d9b0971, 0xbe44da97, 0xbe27739f, 0xbc8db373, 0x3de42015, 0x3e0cf92b, 0xbd1c4597, 0x3dcd097f, 
    0x3bf66cc5, 0x3f072057, 0xbe1d11cc, 0xbd861fde, 0xbe6fa01d, 0x3e8d4170, 0xbdc8825c, 0xbcf4d442, 
    0xbdd77ba4, 0x3dd342e2, 0xbe6ae9b8, 0x3d846843, 0x3c81a864, 0xbdd254ac, 0x3eaa74de, 0x3de66244, 
    0xbcb30079, 0x3ddc4f5a, 0xbe9c4eba, 0xbe0837f8, 0x3e52fcb4, 0x3ea9f6ab, 0xbe4ef87e, 0x3e0d8534, 
    0x3f034b5c, 0xbdf7aaec, 0xbd97f37e, 0xb9be33d9, 0x3e723db8, 0xbe65316d, 0xbdf21b4f, 0xbd9a3d7f, 
    0xbd69a25a, 0x3ec5e57a, 0xbd85daad, 0x3dd0411e, 0xbdee8c7c, 0x3e375ee3, 0x3e54314d, 0x3df7c059, 
    0xbb9da32c, 0x3c1b916f, 0xbd8ea46e, 0x3e8a73af, 0x3d8dd2ea, 0xbd9ade6d, 0x3d24b541, 0xbe0920ae, 
    0x3e323998, 0x3de302c1, 0xbd0f1470, 0xbe366e5a, 0xbe18cb40, 0x3eb4d31b, 0xbd4a28a2, 0x3e1e6650, 
    0x3eaef061, 0xbd740120, 0x3d1458d5, 0xbd88105c, 0x3e862d6f, 0xbe90aeaa, 0xbe4bc6d6, 0xbe16e967, 
    0xbd6c2e70, 0x3e0a76b3, 0xbde20946, 0x3e0344e2, 0x3dbadaf3, 0x3dbdfd80, 0xbe34809d, 0x3e50a43d, 
    0xbcb60a48, 0x3dd80976, 0xbd845dd7, 0x3e405244, 0x3e8d6110, 0x3cbfd513, 0x3cefb210, 0xbe3ea62d, 
    0x3ea203c3, 0x3db8f91b, 0x3da82d5c, 0xbe2563f3, 0x3de1f45e, 0x3eb6bc26, 0xbe85c575, 0x3b896bf5, 
    0xbe8f099a, 0x3e634af2, 0xbdd66b07, 0x3e21e3da, 0xbcf369c7, 0x3d946d50, 0x3da61a12, 0xbccd3465, 
    0xbcc54551, 0x3ecb3640, 0xbe0edc79, 0xbe273d74, 0x3dde90a4, 0xbe2ef11e, 0x3dcea3bc, 0xbce55425, 
    0x3e69dfc3, 0xbd54a9d8, 0x3d086323, 0x3e071a0d, 0xbd0fc0ac, 0xbc3cdd89, 0xbdc29852, 0x3eec6b63, 
    0x3e05e56a, 0x3e9f58c2, 0x3d259417, 0x3d15775b, 0xbe142179, 0x3dfcebad, 0x3d89fa1c, 0xbd828ef6, 
    0xbeb3f2a9, 0x3bf79619, 0xbdd2607a, 0x3ca166ec, 0xbe177a79, 0x3e11f424, 0xbd34676e, 0x3d9897cd, 
    0xbccbc9f8, 0xbd300aa4, 0xbe43b673, 0xbe16af0c, 0x3c3775ac, 0xbde50cfb, 0x3d2f9d4a, 0x3d270eb9, 
    0x3e2fd73c, 0xbd8553ad, 0xbd48681f, 0x3ded36ed, 0xbd8212ca, 0xbdbb024f, 0x3ccc78b2, 0xbc50428c, 
    0x3e1080d9, 0x3e003f9b, 0xbcd11440, 0xbd5f8051, 0xbdf785d2, 0x3e21a6db, 0x3cb7a128, 0xb9d08d0e, 
    0xbd9ee02a, 0xbd01ef01, 0xbe2b0452, 0x3df802e5, 0xbda269ae, 0x3e2ea02c, 0xbe0ed863, 0x3d31cb3b, 
    0x3d1b6697, 0x3e84d4b9, 0xbe1902fb, 0xbdb47ed0, 0x3d884c8f, 0xbe32c0c2, 0xbdc5d79f, 0xbd749368, 
    0xbd5ff334, 0xbc32a2cf, 0xbe0bef00, 0x3db9aa26, 0xbe0fc065, 0xbcf0808f, 0x3df2f4a9, 0x3eb1a10e, 
    0x3d9170eb, 0x3e850418, 0xbddbcadf, 0xbe4acc70, 0xbd5e9b2c, 0x3df0f07c, 0xbd81f501, 0x3c86c08b, 
    0x3e8a9591, 0xbdb60fc8, 0x3d94f3cc, 0x3d381daa, 0x3dc23606, 0x3d6e921e, 0x3d4b247b, 0xbb9aa396, 
    0xbd8e130b, 0xbd563760, 0xbdd2f17f, 0xbda38de7, 0xbde6a2f7, 0xbd76d2a3, 0xbd7cb4d0, 0x3e10cfe1, 
    0x3e178cfa, 0x3e849b55, 0xbd93ae99, 0xbdc1b4c3, 0x3b01a8a0, 0x3b1073ee, 0xbdd3993d, 0xbdde2f21, 
    0x3d07885d, 0x3e117820, 0x3e7a40e9, 0xbd25bae8, 0x3da5811c, 0xbe62f662, 0x3c4a41b3, 0x3c971aea, 
    0xbe0f6fc1, 0xbcae687f, 0x3e06c267, 0x3d87703c, 0x3bc10aee, 0x3e0ccff4, 0x3ddba206, 0xbd81ef0f, 
    0xbccb2810, 0xbd33b4a0, 0x3d179808, 0x3cc9a206, 0xbe053be6, 0x3d88a496, 0x3cdbe53c, 0x3e312126, 
    0xbd6939f0, 0x3e6743a6, 0xbd9a7a7b, 0x3e8a278d, 0xbdb49ac4, 0xbbc4c206, 0x3c8d2fa2, 0x3e4b347e, 
    0x3ec1b835, 0x3e9cac7a, 0x3e2c58d2, 0x3d9b2802, 0xbb103046, 0xbe583f5c, 0x3d651dff, 0x3d1bd874, 
    0x3e9de05b, 0xbcd41a86, 0x3d18a282, 0xbd270542, 0xbcb07b88, 0xbda4e61a, 0x3d558e33, 0xbcabf5aa, 
    0x3d327f4f, 0x3e99a0cc, 0x3e3276a0, 0xbd866d8b, 0x3d57b412, 0x3e17e8b6, 0xbe2dfad1, 0xbd0fd679, 
    0x3c6f56d6, 0x3e4a015d, 0xbe19b22a, 0xba4e5cae, 0x3d4d9223, 0x3c0f1402, 0xbb46ef47, 0x3dfe8bad, 
    0x3ee1eddb, 0x3db5ede5, 0x3ea63d26, 0xbdebdada, 0x3d3685c0, 0xbe62fc71, 0xbd2671a3, 0x3e2c22c1
};

static const uint32_t _k43[] = {
    0x3edf51a0, 0x3f0c72ad, 0xc01a3060, 0x3e511a0c, 0xbff6a286, 0xbe341b11, 0x3ded7547, 0xbfdc5217, 
    0xbfaf79ab, 0x403dc32a, 0x3e2171c8, 0xbf033464, 0xbe97d62a, 0xbcbc9fa0, 0xbf0738e5, 0xbee77adc, 
    0xbfb51f51, 0xbf27e007, 0x3f538474, 0x3fb1effc, 0xbf9b214e, 0xbf5b6f25, 0xbfc15f02, 0x3fd74d0c, 
    0xbf59b61c, 0x3f00f325, 0x40068ee8, 0xbf8cd566, 0xbf2215dc, 0xbfde311a, 0x3ebe9a66, 0xc0090746
};

static const uint32_t _k49[] = {
    0xbf1d39be, 0xbe0163ba, 0x3f1e735c, 0x3e04561d, 0xbec85b80, 0xbe99e545, 0x3fa587cd, 0xbe838165, 
    0x3cf8ff7d, 0xbe44779d, 0xbe2e8812, 0xbebadeed, 0xbeae7959, 0xbf251c8f, 0x3f3676dd, 0xbf98fa38, 
    0xbe3a9bc7, 0x3f6c9d1d, 0xbf1b15e9, 0x3e8b85c7, 0xbf3cd4b9, 0x3f1b57b4, 0xbd7ba67b, 0xbf88ae6b, 
    0xbe5dbb8a, 0x3f1d6eaa, 0xbfa3d5d1, 0x3de7b411, 0xbe9405c7, 0x3b87791c, 0x3db3431a, 0x3f0429d2, 
    0x3fb0e105, 0x3e868ab0, 0xbfdd44ec, 0x3f663fc2, 0xc02ba01c, 0xbeb018eb, 0x3ed28c45, 0xbfe0d9d4, 
    0xbfd1fb2f, 0x3f16a3bf, 0xbf5db3b4, 0x3dd9dd72, 0xbf2b4d52, 0xbe22987b, 0x3ea34e07, 0xbf3d01ae, 
    0xc027312e, 0xbe89da56, 0xbef1c092, 0x3f4a8b5c, 0xbf4476c0, 0xbfd40575, 0xbffe8516, 0x3f842dfa, 
    0xbf2bc4f5, 0x3f236bc5, 0x3fc1a4ca, 0xc025a833, 0xbe9a91ce, 0xbf7c1368, 0x3f9ae70a, 0xc0506cc6, 
    0xc0078676, 0x3fae137d, 0xbf92113d, 0xbf4abcf6, 0xbf156ca6, 0x3f2b8af8, 0xbe1d4b2f, 0xbd74b024, 
    0xbf859ae1, 0x3f596997, 0x3f246358, 0xbe645638, 0xc000747c, 0xbf4de7d8, 0x3f0f4d4d, 0x3f79d4f6, 
    0x3e41bde3, 0xbf08f78e, 0x3fbe311a, 0xbf0aacfa, 0xbfb21bfb, 0x3ba56b08, 0xbecabedc, 0xbf33b155, 
    0xbfc17f80, 0xbf7095c9, 0x3f681bcd, 0x3e633dc4, 0xbfd2c593, 0x3f2f449b, 0xbecc17a5, 0xbed7f756, 
    0xbeef2025, 0x3f32c841, 0xc014fb54, 0x3e486ccc, 0x3f429a41, 0x3f399d70, 0xbf8dc536, 0xbf49ee27, 
    0x3ea0d63d, 0xbeb2f12b, 0xc025a71a, 0xbf10f719, 0x3e9b3f67, 0xbf56c88f, 0xbd0acb4c, 0xbc9b8150, 
    0x3eaefe52, 0x3e9c1a6b, 0xbf81c32f, 0x3ef5d931, 0x3f3cc944, 0x3e9221a2, 0x3f73dfb7, 0xbf67ce8a, 
    0x3f0c4c2c, 0xbea7ba87, 0xbe932b60, 0xbf508c7d, 0xbf98b17d, 0x3f17f5f8, 0xbf3d104a, 0x3f0769ad, 
    0x3e72bb3e, 0xbfad3593, 0xbf7cf5a3, 0xbe7a3a0e, 0xbf36fabb, 0xbe37ef9c, 0xbecf9de3, 0x3f123389, 
    0x3eb86e2e, 0xbe65edd6, 0xbeff5f87, 0x3f2e0193, 0xbf2a95f6, 0xc00234a7, 0x3ed617fb, 0x3f1e4f54, 
    0x3f44f459, 0xbf7c01ef, 0xbe07569c, 0xc0004adc, 0x3f95f8c9, 0x3f4ccda2, 0x3f02ffac, 0xbd4f095a, 
    0x3f62c607, 0x3f81c615, 0xbf4c6bd4, 0xbec0e396, 0x3d998db8, 0xbfcd1efd, 0xbf416f8d, 0xbef0d7c6, 
    0x3efeed76, 0x3f188b7b, 0x3e13bfbb, 0xbfa963f8, 0x3f619792, 0xbe718589, 0x3e8e918c, 0x3ec453ac, 
    0x3ea91578, 0xbf82878d, 0x3f497488, 0xbe75cf20, 0x3f176b03, 0x3f073493, 0xbfdb9982, 0x3f042440, 
    0xbf9a9dd4, 0xbfb1226a, 0x3eda79cf, 0x3e9d5ac0, 0x3e7fdd37, 0xbfbb58c6, 0xbe666144, 0xbdd8fc55, 
    0x3f2d5a1f, 0x3eaa70fa, 0xbcc03e94, 0x3e1b679f, 0x3f799289, 0xbe457ba9, 0xbf1c431d, 0xbeaafbb6, 
    0xbfa90768, 0xbef5856a, 0x3f550077, 0xbf2def36, 0xbf2bca38, 0xc0167e9c, 0x3f10cae1, 0x3f8af5c7, 
    0xbf7e0c0c, 0x3e8e053c, 0x3f84c545, 0x3e8e5c0a, 0x3e672772, 0x3dff7b41, 0x3dad0621, 0x3f8012b7, 
    0x3f20df93, 0x3e86f121, 0xbf54605a, 0xbed01dc7, 0x3e9f80f4, 0xbcb3dd5e, 0xbff5ee9a, 0x3f846e4f, 
    0xbf931e9b, 0xbf6956aa, 0xbf4cae40, 0xbfa35468, 0x3f8b5c37, 0xc013c72e, 0xbf0fda88, 0x3ce046c9, 
    0xbedf1d21, 0x3f5228a6, 0xbf3f499c, 0xbf40e12e, 0xbf6ad469, 0xbfe890d5, 0xbf72cc13, 0x3f8c84a1, 
    0xc0044595, 0x3f0ab998, 0xc01405ec, 0x3f277479, 0x3f6fc289, 0x3f5e7625, 0x3f17f926, 0xbf6b3bab, 
    0x3c1cee06, 0x3eb4ae05, 0xbf2cbacf, 0xbd2a3edb, 0x3da46706, 0xbfad8b8f, 0x3f88247e, 0x3c7e64b9, 
    0xc020e7d7, 0x3eef172d, 0x3ed3f5a2, 0x3f5f8dcd, 0xbf8452e0, 0x3f728ab0, 0xbdecf7f1, 0xc0003d3d, 
    0xbd835cd7, 0xc00bf6e2, 0x3f0c4b7e, 0x3f7046de, 0x3f19edc8, 0x3f9eec52, 0xbfb5f535, 0x3ebcdc9c, 
    0x3f70110b, 0xbf83ed91, 0xbf53686d, 0x3f8371f7, 0xbf083ee3, 0x3eb8bdd3, 0xbe8183a0, 0x3ea957ae, 
    0x3e3fdbe8, 0xbefd71a1, 0xbf90f533, 0xbf6cc87c, 0xbf3b5e2d, 0xbe94ccbe, 0xbfb43dee, 0xbf7c7f5f, 
    0xbf73bdb1, 0xbf3ca8dd, 0x3e9c8dad, 0xbf24171c, 0x3ef80637, 0x3ebec060, 0x3f19bb47, 0x3e8f677a, 
    0xbf6b02a6, 0xbea1915a, 0x3f0eb9e3, 0x3e9d484d, 0x3f2c0efa, 0xc00ea2c2, 0xbf582710, 0xbe2bc3eb, 
    0xbfab508c, 0xbf825274, 0x3e12b152, 0xc00ed053, 0xbf6992ec, 0x3f946a83, 0xbebcdaf8, 0x3f3405ea, 
    0x3e2cb436, 0xbf586d49, 0x3f8eb1bd, 0x3f413f55, 0x3ebab0ec, 0x3f6e5b4c, 0xbe0f6fae, 0xbf311c67, 
    0xbbed550d, 0xbf0c8284, 0xbf8c8013, 0xbec456c9, 0x3dd41604, 0xbe5260e8, 0x3f3817d6, 0x3f6cfc63, 
    0x3f9c57d9, 0xbe98573b, 0xbedb0a57, 0xbe9fe6fc, 0xbec7e6fb, 0x3f1f0e4c, 0xbf2e4d9f, 0xc00631ae, 
    0x3f7bf2a4, 0x3f804fc1, 0x3f3965ff, 0x3f144ec7, 0x3e65072e, 0xbf8842c8, 0xbf51be43, 0xc0024f96, 
    0x3eb1a088, 0x3f073bd9, 0xbcb45f45, 0xbf88963a, 0xc005e04a, 0x3e93fe78, 0x3d9835a9, 0x3e367829, 
    0x3f0dfc34, 0xbfb38a9d, 0xbea4cd0a, 0x3f7d2480, 0xbfaba4b7, 0xbea38ada, 0xbf1c6641, 0xbf707e17
};

static const uint32_t _k51[] = {
    0x3db8b522, 0x3f01784c, 0x3e47dced, 0x3d734abe, 0xbea60aa1, 0xbf08c859, 0x3c329a65, 0x3c82e493, 
    0xbe6b1a03, 0xbe1579df, 0x3d4ee2d6
};

// Memory mapped buffers
#define _K12             ((int *)_k12)                       // s32[28] (112 bytes) 
#define _K18             ((float *)_k18)                     // f32[16,3,26] (4992 bytes) 
#define _K21             ((float *)_k21)                     // f32[16] (64 bytes) 
#define _K25             ((float *)_k25)                     // f32[32,3,16] (6144 bytes) 
#define _K28             ((float *)_k28)                     // f32[32,3,32] (12288 bytes) 
#define _K31             ((float *)_k31)                     // f32[32] (128 bytes) 
#define _K37             ((float *)_k37)                     // f32[32,3,32] (12288 bytes) 
#define _K4              ((float *)_k4)                      // f32[512] (2048 bytes) 
#define _K40             ((float *)_k40)                     // f32[32,3,32] (12288 bytes) 
#define _K43             ((float *)_k43)                     // f32[32] (128 bytes) 
#define _K49             ((float *)_k49)                     // f32[11,32] (1408 bytes) 
#define _K51             ((float *)_k51)                     // f32[11] (44 bytes) 
#define _K16             ((int8_t *)(_state + 0x000008d0))   // s8[13208] (13208 bytes) 
#define _K3              ((int8_t *)(_state + 0x00000000))   // s8[2256] (2256 bytes) 
#define _K7              ((int *)(_state + 0x00003c68))      // s32[24] (96 bytes) 
#define _K8              ((float *)(_state + 0x00003cc8))    // f32[258] (1032 bytes) 
#define _K10             ((float *)(_buffer + 0x00000000))   // f32[257,2] (2056 bytes) 
#define _K11             ((float *)(_buffer + 0x00000808))   // f32[257] (1028 bytes) 
#define _K13             ((float *)(_buffer + 0x00000000))   // f32[26] (104 bytes) 
#define _K14             ((float *)(_buffer + 0x00000068))   // f32[26] (104 bytes) 
#define _K15             ((float *)(_buffer + 0x00000000))   // f32[125,26] (13000 bytes) 
#define _K17             ((float *)(_buffer + 0x000032c8))   // f32[63,16] (4032 bytes) 
#define _K19             ((float *)(_buffer + 0x00000000))   // f32[63,16] (4032 bytes) 
#define _K2              ((float *)(_buffer + 0x00000000))   // f32[512] (2048 bytes) 
#define _K23             ((float *)(_buffer + 0x00000fc0))   // f32[63,16] (4032 bytes) 
#define _K24             ((float *)(_buffer + 0x00001f80))   // f32[63,32] (8064 bytes) 
#define _K26             ((float *)(_buffer + 0x00000000))   // f32[63,32] (8064 bytes) 
#define _K27             ((float *)(_buffer + 0x00001f80))   // f32[63,32] (8064 bytes) 
#define _K29             ((float *)(_buffer + 0x00000000))   // f32[63,32] (8064 bytes) 
#define _K33             ((float *)(_buffer + 0x00001f80))   // f32[63,32] (8064 bytes) 
#define _K35             ((float *)(_buffer + 0x00000000))   // f32[31,32] (3968 bytes) 
#define _K36             ((float *)(_buffer + 0x00000f80))   // f32[31,32] (3968 bytes) 
#define _K38             ((float *)(_buffer + 0x00000000))   // f32[31,32] (3968 bytes) 
#define _K39             ((float *)(_buffer + 0x00000f80))   // f32[31,32] (3968 bytes) 
#define _K41             ((float *)(_buffer + 0x00000000))   // f32[31,32] (3968 bytes) 
#define _K45             ((float *)(_buffer + 0x00000f80))   // f32[31,32] (3968 bytes) 
#define _K47             ((float *)(_buffer + 0x00000000))   // f32[15,32] (1920 bytes) 
#define _K48             ((float *)(_buffer + 0x00000780))   // f32[32] (128 bytes) 
#define _K5              ((float *)(_buffer + 0x00000800))   // f32[512] (2048 bytes) 
#define _K50             ((float *)(_buffer + 0x00000000))   // f32[11] (44 bytes) 
#define _K52             ((float *)(_buffer + 0x0000002c))   // f32[11] (44 bytes) 
#define _K6              ((float *)(_buffer + 0x00001000))   // f32[257,2] (2056 bytes) 
#define _K9              ((float *)(_buffer + 0x00000000))   // f32[512] (2048 bytes) 

// Represents a Circular Buffer
// https://en.wikipedia.org/wiki/Circular_buffer
typedef struct
{
	char *buf;
	int size;		// total bytes allocated in *buf
	int used;		// current bytes used in buffer.
	int read;
	int write;
} cbuffer_t;

#define CBUFFER_SUCCESS 0
#define CBUFFER_NOMEM -1

// Reset instance (clear buffer)
static inline void cbuffer_reset(cbuffer_t* buf) {
	buf->read = 0;
	buf->write = 0;
	buf->used = 0;
}

// Initializes a cbuffer handle with given memory and size.
static inline void cbuffer_init(cbuffer_t *dest, void *mem, int size) {
	dest->buf = mem;
	dest->size = size;
	cbuffer_reset(dest);
}

// Returns the number of free bytes in buffer.
static inline int cbuffer_get_free(cbuffer_t *buf) {
	return buf->size - buf->used;
}

// Returns the number of used bytes in buffer.
static inline int cbuffer_get_used(cbuffer_t *buf) {
	return buf->used;
}

// Writes given data to buffer.
// Returns CBUFFER_SUCCESS or CBUFFER_NOMEM if out of memory.
static inline int cbuffer_enqueue(cbuffer_t *buf, const void *data, int data_size) {
	int free = cbuffer_get_free(buf);

	// Out of memory?
	if (free < data_size)
		return CBUFFER_NOMEM;

	// Is the data split in the end?
	if (buf->write + data_size > buf->size) {
		int first_size = buf->size - buf->write;
		memcpy(buf->buf + buf->write, data, first_size);
		memcpy(buf->buf, ((char *)data) + first_size, data_size - first_size);
	}
	else {
		memcpy(buf->buf + buf->write, data, data_size);
	}
	buf->write += data_size;
	if (buf->write >= buf->size)
		buf->write -= buf->size;

	buf->used += data_size;
	return CBUFFER_SUCCESS;
}

// Advances the read pointer by given count.
// Returns CBUFFER_SUCCESS on success or CBUFFER_NOMEM if count is more than available data
static inline int cbuffer_advance(cbuffer_t *buf, int count) {
	int used = cbuffer_get_used(buf);

	if (count > used)
		return CBUFFER_NOMEM;

	buf->read += count;
	if (buf->read >= buf->size)
		buf->read -= buf->size;

	// Reset pointers to 0 if buffer is empty in order to avoid unwanted wrapps.
	if (buf->read == buf->write) {
		buf->read = 0;
		buf->write = 0;
	}

	buf->used -= count;
	return CBUFFER_SUCCESS;
}

// Returns a read pointer at given offset and  
// updates *can_read_bytes (if not NULL) with the number of bytes that can be read.
// 
// Note! Byte count written to can_read_bytes can be less than what cbuffer_get_used() returns.
// This happens when the read has to be split in two since it's a circular buffer.
static inline void* cbuffer_readptr(cbuffer_t* buf, int offset, int* can_read_bytes)
{
	int a0 = buf->read + offset;
	if (a0 >= buf->size)
		a0 -= buf->size;
	if (can_read_bytes != NULL)
	{
		int c0 = buf->used;
		if (a0 + c0 > buf->size)
			c0 = buf->size - a0;

		*can_read_bytes = c0;
	}
	return buf->buf + a0;
}

// Copies given "count" bytes to the "dst" buffer without advancing the buffer read offset.
// Returns CBUFFER_SUCCESS on success or CBUFFER_NOMEM if count is more than available data.
static inline int cbuffer_copyto(cbuffer_t *buf, void *dst, int count, int offset) {
	
	if (count > cbuffer_get_used(buf))
		return CBUFFER_NOMEM;

	int can_read_bytes;
	void* src_ptr = cbuffer_readptr(buf, offset, &can_read_bytes);

	int c0 = (count < can_read_bytes) ? count : can_read_bytes;
	memcpy(dst, src_ptr, c0);
	
	int c1 = count - c0;

	if (c1 > 0)
		memcpy(((char *)dst) + c0, buf->buf, c1);

	return CBUFFER_SUCCESS;
}

typedef struct {
	cbuffer_t data_buffer;			// Circular Buffer for features
	int input_size;					// Number of bytes in each input chunk
	int window_count;				// Number of input chunks in output window.
} fixwin_t;

#ifdef _MSC_VER
static_assert(sizeof(fixwin_t) <= 64, "Data structure 'fixwin_t' is too big");
#endif

#define IPWIN_RET_SUCCESS 0
#define IPWIN_RET_NODATA -1
#define IPWIN_RET_NOMEM -2

/*
* Try to dequeue a window.
*
* @param handle Pointer to an initialized handle.
* @param dst Pointer where to write window.
* @param stride_count Number of items (of size handle->input_size) to stride window.
* @return IPWIN_RET_SUCCESS (0) or IPWIN_RET_NODATA (-1) is no data is available.
*/
static inline int fixwin_dequeuef32(void* restrict handle, void* restrict dst, int stride_count)
{
	fixwin_t* fep = (fixwin_t*)handle;

	const int stride_bytes = stride_count * fep->input_size;
	const int size = fep->window_count * fep->input_size;
	if (cbuffer_get_used(&fep->data_buffer) >= size) {
		if (cbuffer_copyto(&fep->data_buffer, dst, size, 0) != 0)
			return IPWIN_RET_NOMEM;

		if (cbuffer_advance(&fep->data_buffer, stride_bytes) != 0)
			return IPWIN_RET_NOMEM;

		return IPWIN_RET_SUCCESS;
	}
	return IPWIN_RET_NODATA;
}

static inline void hannmul_f32(const float* restrict a, const float* restrict b, float* restrict result, int d0, int d1)
{
	for (int j = 0; j < d1; j++) {
		for (int i = 0; i < d0; i++) {
			*result++ = *a++ * b[i];
		}
	}
}

static void makeipt(int nw, int *ip)
{
    int j, l, m, m2, p, q;
    
    ip[2] = 0;
    ip[3] = 16;
    m = 2;
    for (l = nw; l > 32; l >>= 2) {
        m2 = m << 1;
        q = m2 << 3;
        for (j = m; j < m2; j++) {
            p = ip[j] << 2;
            ip[m + j] = p;
            ip[m2 + j] = p + q;
        }
        m = m2;
    }
}

static void makewt(int nw, int *ip, float *w)
{
    void makeipt(int nw, int *ip);
    int j, nwh, nw0, nw1;
    float delta, wn4r, wk1r, wk1i, wk3r, wk3i;
    
    ip[0] = nw;
    ip[1] = 1;
    if (nw > 2) {
        nwh = nw >> 1;
        delta = atan(1.0) / nwh;
        wn4r = cos(delta * nwh);
        w[0] = 1;
        w[1] = wn4r;
        if (nwh == 4) {
            w[2] = cos(delta * 2);
            w[3] = sin(delta * 2);
        } else if (nwh > 4) {
            makeipt(nw, ip);
            w[2] = 0.5 / cos(delta * 2);
            w[3] = 0.5 / cos(delta * 6);
            for (j = 4; j < nwh; j += 4) {
                w[j] = cos(delta * j);
                w[j + 1] = sin(delta * j);
                w[j + 2] = cos(3 * delta * j);
                w[j + 3] = -sin(3 * delta * j);
            }
        }
        nw0 = 0;
        while (nwh > 2) {
            nw1 = nw0 + nwh;
            nwh >>= 1;
            w[nw1] = 1;
            w[nw1 + 1] = wn4r;
            if (nwh == 4) {
                wk1r = w[nw0 + 4];
                wk1i = w[nw0 + 5];
                w[nw1 + 2] = wk1r;
                w[nw1 + 3] = wk1i;
            } else if (nwh > 4) {
                wk1r = w[nw0 + 4];
                wk3r = w[nw0 + 6];
                w[nw1 + 2] = 0.5 / wk1r;
                w[nw1 + 3] = 0.5 / wk3r;
                for (j = 4; j < nwh; j += 4) {
                    wk1r = w[nw0 + 2 * j];
                    wk1i = w[nw0 + 2 * j + 1];
                    wk3r = w[nw0 + 2 * j + 2];
                    wk3i = w[nw0 + 2 * j + 3];
                    w[nw1 + j] = wk1r;
                    w[nw1 + j + 1] = wk1i;
                    w[nw1 + j + 2] = wk3r;
                    w[nw1 + j + 3] = wk3i;
                }
            }
            nw0 = nw1;
        }
    }
}

static void makect(int nc, int *ip, float *c)
{
    int j, nch;
    float delta;
    
    ip[1] = nc;
    if (nc > 1) {
        nch = nc >> 1;
        delta = atan(1.0) / nch;
        c[0] = cos(delta * nch);
        c[nch] = 0.5 * c[0];
        for (j = 1; j < nch; j++) {
            c[j] = 0.5 * cos(delta * j);
            c[nc - j] = 0.5 * sin(delta * j);
        }
    }
}

static void bitrv2(int n, int *ip, float *a)
{
    int j, j1, k, k1, l, m, nh, nm;
    float xr, xi, yr, yi;
    
    m = 1;
    for (l = n >> 2; l > 8; l >>= 2) {
        m <<= 1;
    }
    nh = n >> 1;
    nm = 4 * m;
    if (l == 8) {
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 4 * j + 2 * ip[m + k];
                k1 = 4 * k + 2 * ip[m + j];
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 -= nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nh;
                k1 += 2;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 += nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += 2;
                k1 += nh;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 -= nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nh;
                k1 -= 2;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 += nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
            }
            k1 = 4 * k + 2 * ip[m + k];
            j1 = k1 + 2;
            k1 += nh;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 += nm;
            k1 += 2 * nm;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 += nm;
            k1 -= nm;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 -= 2;
            k1 -= nh;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 += nh + 2;
            k1 += nh + 2;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 -= nh - nm;
            k1 += 2 * nm - 2;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
        }
    } else {
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 4 * j + ip[m + k];
                k1 = 4 * k + ip[m + j];
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nh;
                k1 += 2;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += 2;
                k1 += nh;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nh;
                k1 -= 2;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= nm;
                xr = a[j1];
                xi = a[j1 + 1];
                yr = a[k1];
                yi = a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
            }
            k1 = 4 * k + ip[m + k];
            j1 = k1 + 2;
            k1 += nh;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 += nm;
            k1 += nm;
            xr = a[j1];
            xi = a[j1 + 1];
            yr = a[k1];
            yi = a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
        }
    }
}

static void bitrv216(float *a)
{
    float x1r, x1i, x2r, x2i, x3r, x3i, x4r, x4i, 
        x5r, x5i, x7r, x7i, x8r, x8i, x10r, x10i, 
        x11r, x11i, x12r, x12i, x13r, x13i, x14r, x14i;
    
    x1r = a[2];
    x1i = a[3];
    x2r = a[4];
    x2i = a[5];
    x3r = a[6];
    x3i = a[7];
    x4r = a[8];
    x4i = a[9];
    x5r = a[10];
    x5i = a[11];
    x7r = a[14];
    x7i = a[15];
    x8r = a[16];
    x8i = a[17];
    x10r = a[20];
    x10i = a[21];
    x11r = a[22];
    x11i = a[23];
    x12r = a[24];
    x12i = a[25];
    x13r = a[26];
    x13i = a[27];
    x14r = a[28];
    x14i = a[29];
    a[2] = x8r;
    a[3] = x8i;
    a[4] = x4r;
    a[5] = x4i;
    a[6] = x12r;
    a[7] = x12i;
    a[8] = x2r;
    a[9] = x2i;
    a[10] = x10r;
    a[11] = x10i;
    a[14] = x14r;
    a[15] = x14i;
    a[16] = x1r;
    a[17] = x1i;
    a[20] = x5r;
    a[21] = x5i;
    a[22] = x13r;
    a[23] = x13i;
    a[24] = x3r;
    a[25] = x3i;
    a[26] = x11r;
    a[27] = x11i;
    a[28] = x7r;
    a[29] = x7i;
}

static void bitrv208(float *a)
{
    float x1r, x1i, x3r, x3i, x4r, x4i, x6r, x6i;
    
    x1r = a[2];
    x1i = a[3];
    x3r = a[6];
    x3i = a[7];
    x4r = a[8];
    x4i = a[9];
    x6r = a[12];
    x6i = a[13];
    a[2] = x4r;
    a[3] = x4i;
    a[6] = x6r;
    a[7] = x6i;
    a[8] = x1r;
    a[9] = x1i;
    a[12] = x3r;
    a[13] = x3i;
}

static void cftf1st(int n, float *a, float *w)
{
    int j, j0, j1, j2, j3, k, m, mh;
    float wn4r, csc1, csc3, wk1r, wk1i, wk3r, wk3i, 
        wd1r, wd1i, wd3r, wd3i;
    float x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i, 
        y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i;
    
    mh = n >> 3;
    m = 2 * mh;
    j1 = m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[0] + a[j2];
    x0i = a[1] + a[j2 + 1];
    x1r = a[0] - a[j2];
    x1i = a[1] - a[j2 + 1];
    x2r = a[j1] + a[j3];
    x2i = a[j1 + 1] + a[j3 + 1];
    x3r = a[j1] - a[j3];
    x3i = a[j1 + 1] - a[j3 + 1];
    a[0] = x0r + x2r;
    a[1] = x0i + x2i;
    a[j1] = x0r - x2r;
    a[j1 + 1] = x0i - x2i;
    a[j2] = x1r - x3i;
    a[j2 + 1] = x1i + x3r;
    a[j3] = x1r + x3i;
    a[j3 + 1] = x1i - x3r;
    wn4r = w[1];
    csc1 = w[2];
    csc3 = w[3];
    wd1r = 1;
    wd1i = 0;
    wd3r = 1;
    wd3i = 0;
    k = 0;
    for (j = 2; j < mh - 2; j += 4) {
        k += 4;
        wk1r = csc1 * (wd1r + w[k]);
        wk1i = csc1 * (wd1i + w[k + 1]);
        wk3r = csc3 * (wd3r + w[k + 2]);
        wk3i = csc3 * (wd3i + w[k + 3]);
        wd1r = w[k];
        wd1i = w[k + 1];
        wd3r = w[k + 2];
        wd3i = w[k + 3];
        j1 = j + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j] + a[j2];
        x0i = a[j + 1] + a[j2 + 1];
        x1r = a[j] - a[j2];
        x1i = a[j + 1] - a[j2 + 1];
        y0r = a[j + 2] + a[j2 + 2];
        y0i = a[j + 3] + a[j2 + 3];
        y1r = a[j + 2] - a[j2 + 2];
        y1i = a[j + 3] - a[j2 + 3];
        x2r = a[j1] + a[j3];
        x2i = a[j1 + 1] + a[j3 + 1];
        x3r = a[j1] - a[j3];
        x3i = a[j1 + 1] - a[j3 + 1];
        y2r = a[j1 + 2] + a[j3 + 2];
        y2i = a[j1 + 3] + a[j3 + 3];
        y3r = a[j1 + 2] - a[j3 + 2];
        y3i = a[j1 + 3] - a[j3 + 3];
        a[j] = x0r + x2r;
        a[j + 1] = x0i + x2i;
        a[j + 2] = y0r + y2r;
        a[j + 3] = y0i + y2i;
        a[j1] = x0r - x2r;
        a[j1 + 1] = x0i - x2i;
        a[j1 + 2] = y0r - y2r;
        a[j1 + 3] = y0i - y2i;
        x0r = x1r - x3i;
        x0i = x1i + x3r;
        a[j2] = wk1r * x0r - wk1i * x0i;
        a[j2 + 1] = wk1r * x0i + wk1i * x0r;
        x0r = y1r - y3i;
        x0i = y1i + y3r;
        a[j2 + 2] = wd1r * x0r - wd1i * x0i;
        a[j2 + 3] = wd1r * x0i + wd1i * x0r;
        x0r = x1r + x3i;
        x0i = x1i - x3r;
        a[j3] = wk3r * x0r + wk3i * x0i;
        a[j3 + 1] = wk3r * x0i - wk3i * x0r;
        x0r = y1r + y3i;
        x0i = y1i - y3r;
        a[j3 + 2] = wd3r * x0r + wd3i * x0i;
        a[j3 + 3] = wd3r * x0i - wd3i * x0r;
        j0 = m - j;
        j1 = j0 + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j0] + a[j2];
        x0i = a[j0 + 1] + a[j2 + 1];
        x1r = a[j0] - a[j2];
        x1i = a[j0 + 1] - a[j2 + 1];
        y0r = a[j0 - 2] + a[j2 - 2];
        y0i = a[j0 - 1] + a[j2 - 1];
        y1r = a[j0 - 2] - a[j2 - 2];
        y1i = a[j0 - 1] - a[j2 - 1];
        x2r = a[j1] + a[j3];
        x2i = a[j1 + 1] + a[j3 + 1];
        x3r = a[j1] - a[j3];
        x3i = a[j1 + 1] - a[j3 + 1];
        y2r = a[j1 - 2] + a[j3 - 2];
        y2i = a[j1 - 1] + a[j3 - 1];
        y3r = a[j1 - 2] - a[j3 - 2];
        y3i = a[j1 - 1] - a[j3 - 1];
        a[j0] = x0r + x2r;
        a[j0 + 1] = x0i + x2i;
        a[j0 - 2] = y0r + y2r;
        a[j0 - 1] = y0i + y2i;
        a[j1] = x0r - x2r;
        a[j1 + 1] = x0i - x2i;
        a[j1 - 2] = y0r - y2r;
        a[j1 - 1] = y0i - y2i;
        x0r = x1r - x3i;
        x0i = x1i + x3r;
        a[j2] = wk1i * x0r - wk1r * x0i;
        a[j2 + 1] = wk1i * x0i + wk1r * x0r;
        x0r = y1r - y3i;
        x0i = y1i + y3r;
        a[j2 - 2] = wd1i * x0r - wd1r * x0i;
        a[j2 - 1] = wd1i * x0i + wd1r * x0r;
        x0r = x1r + x3i;
        x0i = x1i - x3r;
        a[j3] = wk3i * x0r + wk3r * x0i;
        a[j3 + 1] = wk3i * x0i - wk3r * x0r;
        x0r = y1r + y3i;
        x0i = y1i - y3r;
        a[j3 - 2] = wd3i * x0r + wd3r * x0i;
        a[j3 - 1] = wd3i * x0i - wd3r * x0r;
    }
    wk1r = csc1 * (wd1r + wn4r);
    wk1i = csc1 * (wd1i + wn4r);
    wk3r = csc3 * (wd3r - wn4r);
    wk3i = csc3 * (wd3i - wn4r);
    j0 = mh;
    j1 = j0 + m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[j0 - 2] + a[j2 - 2];
    x0i = a[j0 - 1] + a[j2 - 1];
    x1r = a[j0 - 2] - a[j2 - 2];
    x1i = a[j0 - 1] - a[j2 - 1];
    x2r = a[j1 - 2] + a[j3 - 2];
    x2i = a[j1 - 1] + a[j3 - 1];
    x3r = a[j1 - 2] - a[j3 - 2];
    x3i = a[j1 - 1] - a[j3 - 1];
    a[j0 - 2] = x0r + x2r;
    a[j0 - 1] = x0i + x2i;
    a[j1 - 2] = x0r - x2r;
    a[j1 - 1] = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    a[j2 - 2] = wk1r * x0r - wk1i * x0i;
    a[j2 - 1] = wk1r * x0i + wk1i * x0r;
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    a[j3 - 2] = wk3r * x0r + wk3i * x0i;
    a[j3 - 1] = wk3r * x0i - wk3i * x0r;
    x0r = a[j0] + a[j2];
    x0i = a[j0 + 1] + a[j2 + 1];
    x1r = a[j0] - a[j2];
    x1i = a[j0 + 1] - a[j2 + 1];
    x2r = a[j1] + a[j3];
    x2i = a[j1 + 1] + a[j3 + 1];
    x3r = a[j1] - a[j3];
    x3i = a[j1 + 1] - a[j3 + 1];
    a[j0] = x0r + x2r;
    a[j0 + 1] = x0i + x2i;
    a[j1] = x0r - x2r;
    a[j1 + 1] = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    a[j2] = wn4r * (x0r - x0i);
    a[j2 + 1] = wn4r * (x0i + x0r);
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    a[j3] = -wn4r * (x0r + x0i);
    a[j3 + 1] = -wn4r * (x0i - x0r);
    x0r = a[j0 + 2] + a[j2 + 2];
    x0i = a[j0 + 3] + a[j2 + 3];
    x1r = a[j0 + 2] - a[j2 + 2];
    x1i = a[j0 + 3] - a[j2 + 3];
    x2r = a[j1 + 2] + a[j3 + 2];
    x2i = a[j1 + 3] + a[j3 + 3];
    x3r = a[j1 + 2] - a[j3 + 2];
    x3i = a[j1 + 3] - a[j3 + 3];
    a[j0 + 2] = x0r + x2r;
    a[j0 + 3] = x0i + x2i;
    a[j1 + 2] = x0r - x2r;
    a[j1 + 3] = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    a[j2 + 2] = wk1i * x0r - wk1r * x0i;
    a[j2 + 3] = wk1i * x0i + wk1r * x0r;
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    a[j3 + 2] = wk3i * x0r + wk3r * x0i;
    a[j3 + 3] = wk3i * x0i - wk3r * x0r;
}

static void cftmdl1(int n, float *a, float *w)
{
    int j, j0, j1, j2, j3, k, m, mh;
    float wn4r, wk1r, wk1i, wk3r, wk3i;
    float x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i;
    
    mh = n >> 3;
    m = 2 * mh;
    j1 = m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[0] + a[j2];
    x0i = a[1] + a[j2 + 1];
    x1r = a[0] - a[j2];
    x1i = a[1] - a[j2 + 1];
    x2r = a[j1] + a[j3];
    x2i = a[j1 + 1] + a[j3 + 1];
    x3r = a[j1] - a[j3];
    x3i = a[j1 + 1] - a[j3 + 1];
    a[0] = x0r + x2r;
    a[1] = x0i + x2i;
    a[j1] = x0r - x2r;
    a[j1 + 1] = x0i - x2i;
    a[j2] = x1r - x3i;
    a[j2 + 1] = x1i + x3r;
    a[j3] = x1r + x3i;
    a[j3 + 1] = x1i - x3r;
    wn4r = w[1];
    k = 0;
    for (j = 2; j < mh; j += 2) {
        k += 4;
        wk1r = w[k];
        wk1i = w[k + 1];
        wk3r = w[k + 2];
        wk3i = w[k + 3];
        j1 = j + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j] + a[j2];
        x0i = a[j + 1] + a[j2 + 1];
        x1r = a[j] - a[j2];
        x1i = a[j + 1] - a[j2 + 1];
        x2r = a[j1] + a[j3];
        x2i = a[j1 + 1] + a[j3 + 1];
        x3r = a[j1] - a[j3];
        x3i = a[j1 + 1] - a[j3 + 1];
        a[j] = x0r + x2r;
        a[j + 1] = x0i + x2i;
        a[j1] = x0r - x2r;
        a[j1 + 1] = x0i - x2i;
        x0r = x1r - x3i;
        x0i = x1i + x3r;
        a[j2] = wk1r * x0r - wk1i * x0i;
        a[j2 + 1] = wk1r * x0i + wk1i * x0r;
        x0r = x1r + x3i;
        x0i = x1i - x3r;
        a[j3] = wk3r * x0r + wk3i * x0i;
        a[j3 + 1] = wk3r * x0i - wk3i * x0r;
        j0 = m - j;
        j1 = j0 + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j0] + a[j2];
        x0i = a[j0 + 1] + a[j2 + 1];
        x1r = a[j0] - a[j2];
        x1i = a[j0 + 1] - a[j2 + 1];
        x2r = a[j1] + a[j3];
        x2i = a[j1 + 1] + a[j3 + 1];
        x3r = a[j1] - a[j3];
        x3i = a[j1 + 1] - a[j3 + 1];
        a[j0] = x0r + x2r;
        a[j0 + 1] = x0i + x2i;
        a[j1] = x0r - x2r;
        a[j1 + 1] = x0i - x2i;
        x0r = x1r - x3i;
        x0i = x1i + x3r;
        a[j2] = wk1i * x0r - wk1r * x0i;
        a[j2 + 1] = wk1i * x0i + wk1r * x0r;
        x0r = x1r + x3i;
        x0i = x1i - x3r;
        a[j3] = wk3i * x0r + wk3r * x0i;
        a[j3 + 1] = wk3i * x0i - wk3r * x0r;
    }
    j0 = mh;
    j1 = j0 + m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[j0] + a[j2];
    x0i = a[j0 + 1] + a[j2 + 1];
    x1r = a[j0] - a[j2];
    x1i = a[j0 + 1] - a[j2 + 1];
    x2r = a[j1] + a[j3];
    x2i = a[j1 + 1] + a[j3 + 1];
    x3r = a[j1] - a[j3];
    x3i = a[j1 + 1] - a[j3 + 1];
    a[j0] = x0r + x2r;
    a[j0 + 1] = x0i + x2i;
    a[j1] = x0r - x2r;
    a[j1 + 1] = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    a[j2] = wn4r * (x0r - x0i);
    a[j2 + 1] = wn4r * (x0i + x0r);
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    a[j3] = -wn4r * (x0r + x0i);
    a[j3 + 1] = -wn4r * (x0i - x0r);
}

static void cftmdl2(int n, float *a, float *w)
{
    int j, j0, j1, j2, j3, k, kr, m, mh;
    float wn4r, wk1r, wk1i, wk3r, wk3i, wd1r, wd1i, wd3r, wd3i;
    float x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i, y0r, y0i, y2r, y2i;
    
    mh = n >> 3;
    m = 2 * mh;
    wn4r = w[1];
    j1 = m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[0] - a[j2 + 1];
    x0i = a[1] + a[j2];
    x1r = a[0] + a[j2 + 1];
    x1i = a[1] - a[j2];
    x2r = a[j1] - a[j3 + 1];
    x2i = a[j1 + 1] + a[j3];
    x3r = a[j1] + a[j3 + 1];
    x3i = a[j1 + 1] - a[j3];
    y0r = wn4r * (x2r - x2i);
    y0i = wn4r * (x2i + x2r);
    a[0] = x0r + y0r;
    a[1] = x0i + y0i;
    a[j1] = x0r - y0r;
    a[j1 + 1] = x0i - y0i;
    y0r = wn4r * (x3r - x3i);
    y0i = wn4r * (x3i + x3r);
    a[j2] = x1r - y0i;
    a[j2 + 1] = x1i + y0r;
    a[j3] = x1r + y0i;
    a[j3 + 1] = x1i - y0r;
    k = 0;
    kr = 2 * m;
    for (j = 2; j < mh; j += 2) {
        k += 4;
        wk1r = w[k];
        wk1i = w[k + 1];
        wk3r = w[k + 2];
        wk3i = w[k + 3];
        kr -= 4;
        wd1i = w[kr];
        wd1r = w[kr + 1];
        wd3i = w[kr + 2];
        wd3r = w[kr + 3];
        j1 = j + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j] - a[j2 + 1];
        x0i = a[j + 1] + a[j2];
        x1r = a[j] + a[j2 + 1];
        x1i = a[j + 1] - a[j2];
        x2r = a[j1] - a[j3 + 1];
        x2i = a[j1 + 1] + a[j3];
        x3r = a[j1] + a[j3 + 1];
        x3i = a[j1 + 1] - a[j3];
        y0r = wk1r * x0r - wk1i * x0i;
        y0i = wk1r * x0i + wk1i * x0r;
        y2r = wd1r * x2r - wd1i * x2i;
        y2i = wd1r * x2i + wd1i * x2r;
        a[j] = y0r + y2r;
        a[j + 1] = y0i + y2i;
        a[j1] = y0r - y2r;
        a[j1 + 1] = y0i - y2i;
        y0r = wk3r * x1r + wk3i * x1i;
        y0i = wk3r * x1i - wk3i * x1r;
        y2r = wd3r * x3r + wd3i * x3i;
        y2i = wd3r * x3i - wd3i * x3r;
        a[j2] = y0r + y2r;
        a[j2 + 1] = y0i + y2i;
        a[j3] = y0r - y2r;
        a[j3 + 1] = y0i - y2i;
        j0 = m - j;
        j1 = j0 + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j0] - a[j2 + 1];
        x0i = a[j0 + 1] + a[j2];
        x1r = a[j0] + a[j2 + 1];
        x1i = a[j0 + 1] - a[j2];
        x2r = a[j1] - a[j3 + 1];
        x2i = a[j1 + 1] + a[j3];
        x3r = a[j1] + a[j3 + 1];
        x3i = a[j1 + 1] - a[j3];
        y0r = wd1i * x0r - wd1r * x0i;
        y0i = wd1i * x0i + wd1r * x0r;
        y2r = wk1i * x2r - wk1r * x2i;
        y2i = wk1i * x2i + wk1r * x2r;
        a[j0] = y0r + y2r;
        a[j0 + 1] = y0i + y2i;
        a[j1] = y0r - y2r;
        a[j1 + 1] = y0i - y2i;
        y0r = wd3i * x1r + wd3r * x1i;
        y0i = wd3i * x1i - wd3r * x1r;
        y2r = wk3i * x3r + wk3r * x3i;
        y2i = wk3i * x3i - wk3r * x3r;
        a[j2] = y0r + y2r;
        a[j2 + 1] = y0i + y2i;
        a[j3] = y0r - y2r;
        a[j3 + 1] = y0i - y2i;
    }
    wk1r = w[m];
    wk1i = w[m + 1];
    j0 = mh;
    j1 = j0 + m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[j0] - a[j2 + 1];
    x0i = a[j0 + 1] + a[j2];
    x1r = a[j0] + a[j2 + 1];
    x1i = a[j0 + 1] - a[j2];
    x2r = a[j1] - a[j3 + 1];
    x2i = a[j1 + 1] + a[j3];
    x3r = a[j1] + a[j3 + 1];
    x3i = a[j1 + 1] - a[j3];
    y0r = wk1r * x0r - wk1i * x0i;
    y0i = wk1r * x0i + wk1i * x0r;
    y2r = wk1i * x2r - wk1r * x2i;
    y2i = wk1i * x2i + wk1r * x2r;
    a[j0] = y0r + y2r;
    a[j0 + 1] = y0i + y2i;
    a[j1] = y0r - y2r;
    a[j1 + 1] = y0i - y2i;
    y0r = wk1i * x1r - wk1r * x1i;
    y0i = wk1i * x1i + wk1r * x1r;
    y2r = wk1r * x3r - wk1i * x3i;
    y2i = wk1r * x3i + wk1i * x3r;
    a[j2] = y0r - y2r;
    a[j2 + 1] = y0i - y2i;
    a[j3] = y0r + y2r;
    a[j3 + 1] = y0i + y2i;
}

static int cfttree(int n, int j, int k, float *a, int nw, float *w)
{
    void cftmdl1(int n, float *a, float *w);
    void cftmdl2(int n, float *a, float *w);
    int i, isplt, m;
    
    if ((k & 3) != 0) {
        isplt = k & 1;
        if (isplt != 0) {
            cftmdl1(n, &a[j - n], &w[nw - (n >> 1)]);
        } else {
            cftmdl2(n, &a[j - n], &w[nw - n]);
        }
    } else {
        m = n;
        for (i = k; (i & 3) == 0; i >>= 2) {
            m <<= 2;
        }
        isplt = i & 1;
        if (isplt != 0) {
            while (m > 128) {
                cftmdl1(m, &a[j - m], &w[nw - (m >> 1)]);
                m >>= 2;
            }
        } else {
            while (m > 128) {
                cftmdl2(m, &a[j - m], &w[nw - m]);
                m >>= 2;
            }
        }
    }
    return isplt;
}

static void cftf161(float *a, float *w)
{
    float wn4r, wk1r, wk1i, 
        x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i, 
        y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i, 
        y4r, y4i, y5r, y5i, y6r, y6i, y7r, y7i, 
        y8r, y8i, y9r, y9i, y10r, y10i, y11r, y11i, 
        y12r, y12i, y13r, y13i, y14r, y14i, y15r, y15i;
    
    wn4r = w[1];
    wk1r = w[2];
    wk1i = w[3];
    x0r = a[0] + a[16];
    x0i = a[1] + a[17];
    x1r = a[0] - a[16];
    x1i = a[1] - a[17];
    x2r = a[8] + a[24];
    x2i = a[9] + a[25];
    x3r = a[8] - a[24];
    x3i = a[9] - a[25];
    y0r = x0r + x2r;
    y0i = x0i + x2i;
    y4r = x0r - x2r;
    y4i = x0i - x2i;
    y8r = x1r - x3i;
    y8i = x1i + x3r;
    y12r = x1r + x3i;
    y12i = x1i - x3r;
    x0r = a[2] + a[18];
    x0i = a[3] + a[19];
    x1r = a[2] - a[18];
    x1i = a[3] - a[19];
    x2r = a[10] + a[26];
    x2i = a[11] + a[27];
    x3r = a[10] - a[26];
    x3i = a[11] - a[27];
    y1r = x0r + x2r;
    y1i = x0i + x2i;
    y5r = x0r - x2r;
    y5i = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    y9r = wk1r * x0r - wk1i * x0i;
    y9i = wk1r * x0i + wk1i * x0r;
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    y13r = wk1i * x0r - wk1r * x0i;
    y13i = wk1i * x0i + wk1r * x0r;
    x0r = a[4] + a[20];
    x0i = a[5] + a[21];
    x1r = a[4] - a[20];
    x1i = a[5] - a[21];
    x2r = a[12] + a[28];
    x2i = a[13] + a[29];
    x3r = a[12] - a[28];
    x3i = a[13] - a[29];
    y2r = x0r + x2r;
    y2i = x0i + x2i;
    y6r = x0r - x2r;
    y6i = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    y10r = wn4r * (x0r - x0i);
    y10i = wn4r * (x0i + x0r);
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    y14r = wn4r * (x0r + x0i);
    y14i = wn4r * (x0i - x0r);
    x0r = a[6] + a[22];
    x0i = a[7] + a[23];
    x1r = a[6] - a[22];
    x1i = a[7] - a[23];
    x2r = a[14] + a[30];
    x2i = a[15] + a[31];
    x3r = a[14] - a[30];
    x3i = a[15] - a[31];
    y3r = x0r + x2r;
    y3i = x0i + x2i;
    y7r = x0r - x2r;
    y7i = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    y11r = wk1i * x0r - wk1r * x0i;
    y11i = wk1i * x0i + wk1r * x0r;
    x0r = x1r + x3i;
    x0i = x1i - x3r;
    y15r = wk1r * x0r - wk1i * x0i;
    y15i = wk1r * x0i + wk1i * x0r;
    x0r = y12r - y14r;
    x0i = y12i - y14i;
    x1r = y12r + y14r;
    x1i = y12i + y14i;
    x2r = y13r - y15r;
    x2i = y13i - y15i;
    x3r = y13r + y15r;
    x3i = y13i + y15i;
    a[24] = x0r + x2r;
    a[25] = x0i + x2i;
    a[26] = x0r - x2r;
    a[27] = x0i - x2i;
    a[28] = x1r - x3i;
    a[29] = x1i + x3r;
    a[30] = x1r + x3i;
    a[31] = x1i - x3r;
    x0r = y8r + y10r;
    x0i = y8i + y10i;
    x1r = y8r - y10r;
    x1i = y8i - y10i;
    x2r = y9r + y11r;
    x2i = y9i + y11i;
    x3r = y9r - y11r;
    x3i = y9i - y11i;
    a[16] = x0r + x2r;
    a[17] = x0i + x2i;
    a[18] = x0r - x2r;
    a[19] = x0i - x2i;
    a[20] = x1r - x3i;
    a[21] = x1i + x3r;
    a[22] = x1r + x3i;
    a[23] = x1i - x3r;
    x0r = y5r - y7i;
    x0i = y5i + y7r;
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    x0r = y5r + y7i;
    x0i = y5i - y7r;
    x3r = wn4r * (x0r - x0i);
    x3i = wn4r * (x0i + x0r);
    x0r = y4r - y6i;
    x0i = y4i + y6r;
    x1r = y4r + y6i;
    x1i = y4i - y6r;
    a[8] = x0r + x2r;
    a[9] = x0i + x2i;
    a[10] = x0r - x2r;
    a[11] = x0i - x2i;
    a[12] = x1r - x3i;
    a[13] = x1i + x3r;
    a[14] = x1r + x3i;
    a[15] = x1i - x3r;
    x0r = y0r + y2r;
    x0i = y0i + y2i;
    x1r = y0r - y2r;
    x1i = y0i - y2i;
    x2r = y1r + y3r;
    x2i = y1i + y3i;
    x3r = y1r - y3r;
    x3i = y1i - y3i;
    a[0] = x0r + x2r;
    a[1] = x0i + x2i;
    a[2] = x0r - x2r;
    a[3] = x0i - x2i;
    a[4] = x1r - x3i;
    a[5] = x1i + x3r;
    a[6] = x1r + x3i;
    a[7] = x1i - x3r;
}

static void cftf162(float *a, float *w)
{
    float wn4r, wk1r, wk1i, wk2r, wk2i, wk3r, wk3i, 
        x0r, x0i, x1r, x1i, x2r, x2i, 
        y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i, 
        y4r, y4i, y5r, y5i, y6r, y6i, y7r, y7i, 
        y8r, y8i, y9r, y9i, y10r, y10i, y11r, y11i, 
        y12r, y12i, y13r, y13i, y14r, y14i, y15r, y15i;
    
    wn4r = w[1];
    wk1r = w[4];
    wk1i = w[5];
    wk3r = w[6];
    wk3i = -w[7];
    wk2r = w[8];
    wk2i = w[9];
    x1r = a[0] - a[17];
    x1i = a[1] + a[16];
    x0r = a[8] - a[25];
    x0i = a[9] + a[24];
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    y0r = x1r + x2r;
    y0i = x1i + x2i;
    y4r = x1r - x2r;
    y4i = x1i - x2i;
    x1r = a[0] + a[17];
    x1i = a[1] - a[16];
    x0r = a[8] + a[25];
    x0i = a[9] - a[24];
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    y8r = x1r - x2i;
    y8i = x1i + x2r;
    y12r = x1r + x2i;
    y12i = x1i - x2r;
    x0r = a[2] - a[19];
    x0i = a[3] + a[18];
    x1r = wk1r * x0r - wk1i * x0i;
    x1i = wk1r * x0i + wk1i * x0r;
    x0r = a[10] - a[27];
    x0i = a[11] + a[26];
    x2r = wk3i * x0r - wk3r * x0i;
    x2i = wk3i * x0i + wk3r * x0r;
    y1r = x1r + x2r;
    y1i = x1i + x2i;
    y5r = x1r - x2r;
    y5i = x1i - x2i;
    x0r = a[2] + a[19];
    x0i = a[3] - a[18];
    x1r = wk3r * x0r - wk3i * x0i;
    x1i = wk3r * x0i + wk3i * x0r;
    x0r = a[10] + a[27];
    x0i = a[11] - a[26];
    x2r = wk1r * x0r + wk1i * x0i;
    x2i = wk1r * x0i - wk1i * x0r;
    y9r = x1r - x2r;
    y9i = x1i - x2i;
    y13r = x1r + x2r;
    y13i = x1i + x2i;
    x0r = a[4] - a[21];
    x0i = a[5] + a[20];
    x1r = wk2r * x0r - wk2i * x0i;
    x1i = wk2r * x0i + wk2i * x0r;
    x0r = a[12] - a[29];
    x0i = a[13] + a[28];
    x2r = wk2i * x0r - wk2r * x0i;
    x2i = wk2i * x0i + wk2r * x0r;
    y2r = x1r + x2r;
    y2i = x1i + x2i;
    y6r = x1r - x2r;
    y6i = x1i - x2i;
    x0r = a[4] + a[21];
    x0i = a[5] - a[20];
    x1r = wk2i * x0r - wk2r * x0i;
    x1i = wk2i * x0i + wk2r * x0r;
    x0r = a[12] + a[29];
    x0i = a[13] - a[28];
    x2r = wk2r * x0r - wk2i * x0i;
    x2i = wk2r * x0i + wk2i * x0r;
    y10r = x1r - x2r;
    y10i = x1i - x2i;
    y14r = x1r + x2r;
    y14i = x1i + x2i;
    x0r = a[6] - a[23];
    x0i = a[7] + a[22];
    x1r = wk3r * x0r - wk3i * x0i;
    x1i = wk3r * x0i + wk3i * x0r;
    x0r = a[14] - a[31];
    x0i = a[15] + a[30];
    x2r = wk1i * x0r - wk1r * x0i;
    x2i = wk1i * x0i + wk1r * x0r;
    y3r = x1r + x2r;
    y3i = x1i + x2i;
    y7r = x1r - x2r;
    y7i = x1i - x2i;
    x0r = a[6] + a[23];
    x0i = a[7] - a[22];
    x1r = wk1i * x0r + wk1r * x0i;
    x1i = wk1i * x0i - wk1r * x0r;
    x0r = a[14] + a[31];
    x0i = a[15] - a[30];
    x2r = wk3i * x0r - wk3r * x0i;
    x2i = wk3i * x0i + wk3r * x0r;
    y11r = x1r + x2r;
    y11i = x1i + x2i;
    y15r = x1r - x2r;
    y15i = x1i - x2i;
    x1r = y0r + y2r;
    x1i = y0i + y2i;
    x2r = y1r + y3r;
    x2i = y1i + y3i;
    a[0] = x1r + x2r;
    a[1] = x1i + x2i;
    a[2] = x1r - x2r;
    a[3] = x1i - x2i;
    x1r = y0r - y2r;
    x1i = y0i - y2i;
    x2r = y1r - y3r;
    x2i = y1i - y3i;
    a[4] = x1r - x2i;
    a[5] = x1i + x2r;
    a[6] = x1r + x2i;
    a[7] = x1i - x2r;
    x1r = y4r - y6i;
    x1i = y4i + y6r;
    x0r = y5r - y7i;
    x0i = y5i + y7r;
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    a[8] = x1r + x2r;
    a[9] = x1i + x2i;
    a[10] = x1r - x2r;
    a[11] = x1i - x2i;
    x1r = y4r + y6i;
    x1i = y4i - y6r;
    x0r = y5r + y7i;
    x0i = y5i - y7r;
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    a[12] = x1r - x2i;
    a[13] = x1i + x2r;
    a[14] = x1r + x2i;
    a[15] = x1i - x2r;
    x1r = y8r + y10r;
    x1i = y8i + y10i;
    x2r = y9r - y11r;
    x2i = y9i - y11i;
    a[16] = x1r + x2r;
    a[17] = x1i + x2i;
    a[18] = x1r - x2r;
    a[19] = x1i - x2i;
    x1r = y8r - y10r;
    x1i = y8i - y10i;
    x2r = y9r + y11r;
    x2i = y9i + y11i;
    a[20] = x1r - x2i;
    a[21] = x1i + x2r;
    a[22] = x1r + x2i;
    a[23] = x1i - x2r;
    x1r = y12r - y14i;
    x1i = y12i + y14r;
    x0r = y13r + y15i;
    x0i = y13i - y15r;
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    a[24] = x1r + x2r;
    a[25] = x1i + x2i;
    a[26] = x1r - x2r;
    a[27] = x1i - x2i;
    x1r = y12r + y14i;
    x1i = y12i - y14r;
    x0r = y13r - y15i;
    x0i = y13i + y15r;
    x2r = wn4r * (x0r - x0i);
    x2i = wn4r * (x0i + x0r);
    a[28] = x1r - x2i;
    a[29] = x1i + x2r;
    a[30] = x1r + x2i;
    a[31] = x1i - x2r;
}

static void cftf081(float *a, float *w)
{
    float wn4r, x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i, 
        y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i, 
        y4r, y4i, y5r, y5i, y6r, y6i, y7r, y7i;
    
    wn4r = w[1];
    x0r = a[0] + a[8];
    x0i = a[1] + a[9];
    x1r = a[0] - a[8];
    x1i = a[1] - a[9];
    x2r = a[4] + a[12];
    x2i = a[5] + a[13];
    x3r = a[4] - a[12];
    x3i = a[5] - a[13];
    y0r = x0r + x2r;
    y0i = x0i + x2i;
    y2r = x0r - x2r;
    y2i = x0i - x2i;
    y1r = x1r - x3i;
    y1i = x1i + x3r;
    y3r = x1r + x3i;
    y3i = x1i - x3r;
    x0r = a[2] + a[10];
    x0i = a[3] + a[11];
    x1r = a[2] - a[10];
    x1i = a[3] - a[11];
    x2r = a[6] + a[14];
    x2i = a[7] + a[15];
    x3r = a[6] - a[14];
    x3i = a[7] - a[15];
    y4r = x0r + x2r;
    y4i = x0i + x2i;
    y6r = x0r - x2r;
    y6i = x0i - x2i;
    x0r = x1r - x3i;
    x0i = x1i + x3r;
    x2r = x1r + x3i;
    x2i = x1i - x3r;
    y5r = wn4r * (x0r - x0i);
    y5i = wn4r * (x0r + x0i);
    y7r = wn4r * (x2r - x2i);
    y7i = wn4r * (x2r + x2i);
    a[8] = y1r + y5r;
    a[9] = y1i + y5i;
    a[10] = y1r - y5r;
    a[11] = y1i - y5i;
    a[12] = y3r - y7i;
    a[13] = y3i + y7r;
    a[14] = y3r + y7i;
    a[15] = y3i - y7r;
    a[0] = y0r + y4r;
    a[1] = y0i + y4i;
    a[2] = y0r - y4r;
    a[3] = y0i - y4i;
    a[4] = y2r - y6i;
    a[5] = y2i + y6r;
    a[6] = y2r + y6i;
    a[7] = y2i - y6r;
}

static void cftf082(float *a, float *w)
{
    float wn4r, wk1r, wk1i, x0r, x0i, x1r, x1i, 
        y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i, 
        y4r, y4i, y5r, y5i, y6r, y6i, y7r, y7i;
    
    wn4r = w[1];
    wk1r = w[2];
    wk1i = w[3];
    y0r = a[0] - a[9];
    y0i = a[1] + a[8];
    y1r = a[0] + a[9];
    y1i = a[1] - a[8];
    x0r = a[4] - a[13];
    x0i = a[5] + a[12];
    y2r = wn4r * (x0r - x0i);
    y2i = wn4r * (x0i + x0r);
    x0r = a[4] + a[13];
    x0i = a[5] - a[12];
    y3r = wn4r * (x0r - x0i);
    y3i = wn4r * (x0i + x0r);
    x0r = a[2] - a[11];
    x0i = a[3] + a[10];
    y4r = wk1r * x0r - wk1i * x0i;
    y4i = wk1r * x0i + wk1i * x0r;
    x0r = a[2] + a[11];
    x0i = a[3] - a[10];
    y5r = wk1i * x0r - wk1r * x0i;
    y5i = wk1i * x0i + wk1r * x0r;
    x0r = a[6] - a[15];
    x0i = a[7] + a[14];
    y6r = wk1i * x0r - wk1r * x0i;
    y6i = wk1i * x0i + wk1r * x0r;
    x0r = a[6] + a[15];
    x0i = a[7] - a[14];
    y7r = wk1r * x0r - wk1i * x0i;
    y7i = wk1r * x0i + wk1i * x0r;
    x0r = y0r + y2r;
    x0i = y0i + y2i;
    x1r = y4r + y6r;
    x1i = y4i + y6i;
    a[0] = x0r + x1r;
    a[1] = x0i + x1i;
    a[2] = x0r - x1r;
    a[3] = x0i - x1i;
    x0r = y0r - y2r;
    x0i = y0i - y2i;
    x1r = y4r - y6r;
    x1i = y4i - y6i;
    a[4] = x0r - x1i;
    a[5] = x0i + x1r;
    a[6] = x0r + x1i;
    a[7] = x0i - x1r;
    x0r = y1r - y3i;
    x0i = y1i + y3r;
    x1r = y5r - y7r;
    x1i = y5i - y7i;
    a[8] = x0r + x1r;
    a[9] = x0i + x1i;
    a[10] = x0r - x1r;
    a[11] = x0i - x1i;
    x0r = y1r + y3i;
    x0i = y1i - y3r;
    x1r = y5r + y7r;
    x1i = y5i + y7i;
    a[12] = x0r - x1i;
    a[13] = x0i + x1r;
    a[14] = x0r + x1i;
    a[15] = x0i - x1r;
}

static void cftleaf(int n, int isplt, float *a, int nw, float *w)
{
    void cftmdl1(int n, float *a, float *w);
    void cftmdl2(int n, float *a, float *w);
    void cftf161(float *a, float *w);
    void cftf162(float *a, float *w);
    void cftf081(float *a, float *w);
    void cftf082(float *a, float *w);
    
    if (n == 512) {
        cftmdl1(128, a, &w[nw - 64]);
        cftf161(a, &w[nw - 8]);
        cftf162(&a[32], &w[nw - 32]);
        cftf161(&a[64], &w[nw - 8]);
        cftf161(&a[96], &w[nw - 8]);
        cftmdl2(128, &a[128], &w[nw - 128]);
        cftf161(&a[128], &w[nw - 8]);
        cftf162(&a[160], &w[nw - 32]);
        cftf161(&a[192], &w[nw - 8]);
        cftf162(&a[224], &w[nw - 32]);
        cftmdl1(128, &a[256], &w[nw - 64]);
        cftf161(&a[256], &w[nw - 8]);
        cftf162(&a[288], &w[nw - 32]);
        cftf161(&a[320], &w[nw - 8]);
        cftf161(&a[352], &w[nw - 8]);
        if (isplt != 0) {
            cftmdl1(128, &a[384], &w[nw - 64]);
            cftf161(&a[480], &w[nw - 8]);
        } else {
            cftmdl2(128, &a[384], &w[nw - 128]);
            cftf162(&a[480], &w[nw - 32]);
        }
        cftf161(&a[384], &w[nw - 8]);
        cftf162(&a[416], &w[nw - 32]);
        cftf161(&a[448], &w[nw - 8]);
    } else {
        cftmdl1(64, a, &w[nw - 32]);
        cftf081(a, &w[nw - 8]);
        cftf082(&a[16], &w[nw - 8]);
        cftf081(&a[32], &w[nw - 8]);
        cftf081(&a[48], &w[nw - 8]);
        cftmdl2(64, &a[64], &w[nw - 64]);
        cftf081(&a[64], &w[nw - 8]);
        cftf082(&a[80], &w[nw - 8]);
        cftf081(&a[96], &w[nw - 8]);
        cftf082(&a[112], &w[nw - 8]);
        cftmdl1(64, &a[128], &w[nw - 32]);
        cftf081(&a[128], &w[nw - 8]);
        cftf082(&a[144], &w[nw - 8]);
        cftf081(&a[160], &w[nw - 8]);
        cftf081(&a[176], &w[nw - 8]);
        if (isplt != 0) {
            cftmdl1(64, &a[192], &w[nw - 32]);
            cftf081(&a[240], &w[nw - 8]);
        } else {
            cftmdl2(64, &a[192], &w[nw - 64]);
            cftf082(&a[240], &w[nw - 8]);
        }
        cftf081(&a[192], &w[nw - 8]);
        cftf082(&a[208], &w[nw - 8]);
        cftf081(&a[224], &w[nw - 8]);
    }
}

static void cftrec4(int n, float *a, int nw, float *w)
{
    int cfttree(int n, int j, int k, float *a, int nw, float *w);
    void cftleaf(int n, int isplt, float *a, int nw, float *w);
    void cftmdl1(int n, float *a, float *w);
    int isplt, j, k, m;
    
    m = n;
    while (m > 512) {
        m >>= 2;
        cftmdl1(m, &a[n - m], &w[nw - (m >> 1)]);
    }
    cftleaf(m, 1, &a[n - m], nw, w);
    k = 0;
    for (j = n - m; j > 0; j -= m) {
        k++;
        isplt = cfttree(m, j, k, a, nw, w);
        cftleaf(m, isplt, &a[j - m], nw, w);
    }
}

static void cftfx41(int n, float *a, int nw, float *w)
{
    void cftf161(float *a, float *w);
    void cftf162(float *a, float *w);
    void cftf081(float *a, float *w);
    void cftf082(float *a, float *w);
    
    if (n == 128) {
        cftf161(a, &w[nw - 8]);
        cftf162(&a[32], &w[nw - 32]);
        cftf161(&a[64], &w[nw - 8]);
        cftf161(&a[96], &w[nw - 8]);
    } else {
        cftf081(a, &w[nw - 8]);
        cftf082(&a[16], &w[nw - 8]);
        cftf081(&a[32], &w[nw - 8]);
        cftf081(&a[48], &w[nw - 8]);
    }
}

static void cftf040(float *a)
{
    float x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i;
    
    x0r = a[0] + a[4];
    x0i = a[1] + a[5];
    x1r = a[0] - a[4];
    x1i = a[1] - a[5];
    x2r = a[2] + a[6];
    x2i = a[3] + a[7];
    x3r = a[2] - a[6];
    x3i = a[3] - a[7];
    a[0] = x0r + x2r;
    a[1] = x0i + x2i;
    a[2] = x1r - x3i;
    a[3] = x1i + x3r;
    a[4] = x0r - x2r;
    a[5] = x0i - x2i;
    a[6] = x1r + x3i;
    a[7] = x1i - x3r;
}

static void cftx020(float *a)
{
    float x0r, x0i;
    
    x0r = a[0] - a[2];
    x0i = a[1] - a[3];
    a[0] += a[2];
    a[1] += a[3];
    a[2] = x0r;
    a[3] = x0i;
}

#ifdef USE_CDFT_THREADS
struct cdft_arg_st {
    int n0;
    int n;
    float *a;
    int nw;
    float *w;
};
typedef struct cdft_arg_st cdft_arg_t;


static void cftrec4_th(int n, float *a, int nw, float *w)
{
    void *cftrec1_th(void *p);
    void *cftrec2_th(void *p);
    int i, idiv4, m, nthread;
    cdft_thread_t th[4];
    cdft_arg_t ag[4];
    
    nthread = 2;
    idiv4 = 0;
    m = n >> 1;
    if (n > CDFT_4THREADS_BEGIN_N) {
        nthread = 4;
        idiv4 = 1;
        m >>= 1;
    }
    for (i = 0; i < nthread; i++) {
        ag[i].n0 = n;
        ag[i].n = m;
        ag[i].a = &a[i * m];
        ag[i].nw = nw;
        ag[i].w = w;
        if (i != idiv4) {
            cdft_thread_create(&th[i], cftrec1_th, &ag[i]);
        } else {
            cdft_thread_create(&th[i], cftrec2_th, &ag[i]);
        }
    }
    for (i = 0; i < nthread; i++) {
        cdft_thread_wait(th[i]);
    }
}


static void *cftrec1_th(void *p)
{
    int cfttree(int n, int j, int k, float *a, int nw, float *w);
    void cftleaf(int n, int isplt, float *a, int nw, float *w);
    void cftmdl1(int n, float *a, float *w);
    int isplt, j, k, m, n, n0, nw;
    float *a, *w;
    
    n0 = ((cdft_arg_t *) p)->n0;
    n = ((cdft_arg_t *) p)->n;
    a = ((cdft_arg_t *) p)->a;
    nw = ((cdft_arg_t *) p)->nw;
    w = ((cdft_arg_t *) p)->w;
    m = n0;
    while (m > 512) {
        m >>= 2;
        cftmdl1(m, &a[n - m], &w[nw - (m >> 1)]);
    }
    cftleaf(m, 1, &a[n - m], nw, w);
    k = 0;
    for (j = n - m; j > 0; j -= m) {
        k++;
        isplt = cfttree(m, j, k, a, nw, w);
        cftleaf(m, isplt, &a[j - m], nw, w);
    }
    return (void *) 0;
}


static void *cftrec2_th(void *p)
{
    int cfttree(int n, int j, int k, float *a, int nw, float *w);
    void cftleaf(int n, int isplt, float *a, int nw, float *w);
    void cftmdl2(int n, float *a, float *w);
    int isplt, j, k, m, n, n0, nw;
    float *a, *w;
    
    n0 = ((cdft_arg_t *) p)->n0;
    n = ((cdft_arg_t *) p)->n;
    a = ((cdft_arg_t *) p)->a;
    nw = ((cdft_arg_t *) p)->nw;
    w = ((cdft_arg_t *) p)->w;
    k = 1;
    m = n0;
    while (m > 512) {
        m >>= 2;
        k <<= 2;
        cftmdl2(m, &a[n - m], &w[nw - m]);
    }
    cftleaf(m, 0, &a[n - m], nw, w);
    k >>= 1;
    for (j = n - m; j > 0; j -= m) {
        k++;
        isplt = cfttree(m, j, k, a, nw, w);
        cftleaf(m, isplt, &a[j - m], nw, w);
    }
    return (void *) 0;
}
#endif /* USE_CDFT_THREADS */

static void cftfsub(int n, float *a, int *ip, int nw, float *w)
{
    void bitrv2(int n, int *ip, float *a);
    void bitrv216(float *a);
    void bitrv208(float *a);
    void cftf1st(int n, float *a, float *w);
    void cftrec4(int n, float *a, int nw, float *w);
    void cftleaf(int n, int isplt, float *a, int nw, float *w);
    void cftfx41(int n, float *a, int nw, float *w);
    void cftf161(float *a, float *w);
    void cftf081(float *a, float *w);
    void cftf040(float *a);
    void cftx020(float *a);
#ifdef USE_CDFT_THREADS
    void cftrec4_th(int n, float *a, int nw, float *w);
#endif /* USE_CDFT_THREADS */
    
    if (n > 8) {
        if (n > 32) {
            cftf1st(n, a, &w[nw - (n >> 2)]);
#ifdef USE_CDFT_THREADS
            if (n > CDFT_THREADS_BEGIN_N) {
                cftrec4_th(n, a, nw, w);
            } else 
#endif /* USE_CDFT_THREADS */
            if (n > 512) {
                cftrec4(n, a, nw, w);
            } else if (n > 128) {
                cftleaf(n, 1, a, nw, w);
            } else {
                cftfx41(n, a, nw, w);
            }
            bitrv2(n, ip, a);
        } else if (n == 32) {
            cftf161(a, &w[nw - 8]);
            bitrv216(a);
        } else {
            cftf081(a, w);
            bitrv208(a);
        }
    } else if (n == 8) {
        cftf040(a);
    } else if (n == 4) {
        cftx020(a);
    }
}

static void bitrv2conj(int n, int *ip, float *a)
{
    int j, j1, k, k1, l, m, nh, nm;
    float xr, xi, yr, yi;
    
    m = 1;
    for (l = n >> 2; l > 8; l >>= 2) {
        m <<= 1;
    }
    nh = n >> 1;
    nm = 4 * m;
    if (l == 8) {
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 4 * j + 2 * ip[m + k];
                k1 = 4 * k + 2 * ip[m + j];
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 -= nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nh;
                k1 += 2;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 += nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += 2;
                k1 += nh;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 -= nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nh;
                k1 -= 2;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 += nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= 2 * nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
            }
            k1 = 4 * k + 2 * ip[m + k];
            j1 = k1 + 2;
            k1 += nh;
            a[j1 - 1] = -a[j1 - 1];
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            a[k1 + 3] = -a[k1 + 3];
            j1 += nm;
            k1 += 2 * nm;
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 += nm;
            k1 -= nm;
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 -= 2;
            k1 -= nh;
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 += nh + 2;
            k1 += nh + 2;
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            j1 -= nh - nm;
            k1 += 2 * nm - 2;
            a[j1 - 1] = -a[j1 - 1];
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            a[k1 + 3] = -a[k1 + 3];
        }
    } else {
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1 = 4 * j + ip[m + k];
                k1 = 4 * k + ip[m + j];
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nh;
                k1 += 2;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += 2;
                k1 += nh;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 += nm;
                k1 += nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nh;
                k1 -= 2;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
                j1 -= nm;
                k1 -= nm;
                xr = a[j1];
                xi = -a[j1 + 1];
                yr = a[k1];
                yi = -a[k1 + 1];
                a[j1] = yr;
                a[j1 + 1] = yi;
                a[k1] = xr;
                a[k1 + 1] = xi;
            }
            k1 = 4 * k + ip[m + k];
            j1 = k1 + 2;
            k1 += nh;
            a[j1 - 1] = -a[j1 - 1];
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            a[k1 + 3] = -a[k1 + 3];
            j1 += nm;
            k1 += nm;
            a[j1 - 1] = -a[j1 - 1];
            xr = a[j1];
            xi = -a[j1 + 1];
            yr = a[k1];
            yi = -a[k1 + 1];
            a[j1] = yr;
            a[j1 + 1] = yi;
            a[k1] = xr;
            a[k1 + 1] = xi;
            a[k1 + 3] = -a[k1 + 3];
        }
    }
}

static void bitrv216neg(float *a)
{
    float x1r, x1i, x2r, x2i, x3r, x3i, x4r, x4i, 
        x5r, x5i, x6r, x6i, x7r, x7i, x8r, x8i, 
        x9r, x9i, x10r, x10i, x11r, x11i, x12r, x12i, 
        x13r, x13i, x14r, x14i, x15r, x15i;
    
    x1r = a[2];
    x1i = a[3];
    x2r = a[4];
    x2i = a[5];
    x3r = a[6];
    x3i = a[7];
    x4r = a[8];
    x4i = a[9];
    x5r = a[10];
    x5i = a[11];
    x6r = a[12];
    x6i = a[13];
    x7r = a[14];
    x7i = a[15];
    x8r = a[16];
    x8i = a[17];
    x9r = a[18];
    x9i = a[19];
    x10r = a[20];
    x10i = a[21];
    x11r = a[22];
    x11i = a[23];
    x12r = a[24];
    x12i = a[25];
    x13r = a[26];
    x13i = a[27];
    x14r = a[28];
    x14i = a[29];
    x15r = a[30];
    x15i = a[31];
    a[2] = x15r;
    a[3] = x15i;
    a[4] = x7r;
    a[5] = x7i;
    a[6] = x11r;
    a[7] = x11i;
    a[8] = x3r;
    a[9] = x3i;
    a[10] = x13r;
    a[11] = x13i;
    a[12] = x5r;
    a[13] = x5i;
    a[14] = x9r;
    a[15] = x9i;
    a[16] = x1r;
    a[17] = x1i;
    a[18] = x14r;
    a[19] = x14i;
    a[20] = x6r;
    a[21] = x6i;
    a[22] = x10r;
    a[23] = x10i;
    a[24] = x2r;
    a[25] = x2i;
    a[26] = x12r;
    a[27] = x12i;
    a[28] = x4r;
    a[29] = x4i;
    a[30] = x8r;
    a[31] = x8i;
}

static void bitrv208neg(float *a)
{
    float x1r, x1i, x2r, x2i, x3r, x3i, x4r, x4i, 
        x5r, x5i, x6r, x6i, x7r, x7i;
    
    x1r = a[2];
    x1i = a[3];
    x2r = a[4];
    x2i = a[5];
    x3r = a[6];
    x3i = a[7];
    x4r = a[8];
    x4i = a[9];
    x5r = a[10];
    x5i = a[11];
    x6r = a[12];
    x6i = a[13];
    x7r = a[14];
    x7i = a[15];
    a[2] = x7r;
    a[3] = x7i;
    a[4] = x3r;
    a[5] = x3i;
    a[6] = x5r;
    a[7] = x5i;
    a[8] = x1r;
    a[9] = x1i;
    a[10] = x6r;
    a[11] = x6i;
    a[12] = x2r;
    a[13] = x2i;
    a[14] = x4r;
    a[15] = x4i;
}

static void cftb1st(int n, float *a, float *w)
{
    int j, j0, j1, j2, j3, k, m, mh;
    float wn4r, csc1, csc3, wk1r, wk1i, wk3r, wk3i, 
        wd1r, wd1i, wd3r, wd3i;
    float x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i, 
        y0r, y0i, y1r, y1i, y2r, y2i, y3r, y3i;
    
    mh = n >> 3;
    m = 2 * mh;
    j1 = m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[0] + a[j2];
    x0i = -a[1] - a[j2 + 1];
    x1r = a[0] - a[j2];
    x1i = -a[1] + a[j2 + 1];
    x2r = a[j1] + a[j3];
    x2i = a[j1 + 1] + a[j3 + 1];
    x3r = a[j1] - a[j3];
    x3i = a[j1 + 1] - a[j3 + 1];
    a[0] = x0r + x2r;
    a[1] = x0i - x2i;
    a[j1] = x0r - x2r;
    a[j1 + 1] = x0i + x2i;
    a[j2] = x1r + x3i;
    a[j2 + 1] = x1i + x3r;
    a[j3] = x1r - x3i;
    a[j3 + 1] = x1i - x3r;
    wn4r = w[1];
    csc1 = w[2];
    csc3 = w[3];
    wd1r = 1;
    wd1i = 0;
    wd3r = 1;
    wd3i = 0;
    k = 0;
    for (j = 2; j < mh - 2; j += 4) {
        k += 4;
        wk1r = csc1 * (wd1r + w[k]);
        wk1i = csc1 * (wd1i + w[k + 1]);
        wk3r = csc3 * (wd3r + w[k + 2]);
        wk3i = csc3 * (wd3i + w[k + 3]);
        wd1r = w[k];
        wd1i = w[k + 1];
        wd3r = w[k + 2];
        wd3i = w[k + 3];
        j1 = j + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j] + a[j2];
        x0i = -a[j + 1] - a[j2 + 1];
        x1r = a[j] - a[j2];
        x1i = -a[j + 1] + a[j2 + 1];
        y0r = a[j + 2] + a[j2 + 2];
        y0i = -a[j + 3] - a[j2 + 3];
        y1r = a[j + 2] - a[j2 + 2];
        y1i = -a[j + 3] + a[j2 + 3];
        x2r = a[j1] + a[j3];
        x2i = a[j1 + 1] + a[j3 + 1];
        x3r = a[j1] - a[j3];
        x3i = a[j1 + 1] - a[j3 + 1];
        y2r = a[j1 + 2] + a[j3 + 2];
        y2i = a[j1 + 3] + a[j3 + 3];
        y3r = a[j1 + 2] - a[j3 + 2];
        y3i = a[j1 + 3] - a[j3 + 3];
        a[j] = x0r + x2r;
        a[j + 1] = x0i - x2i;
        a[j + 2] = y0r + y2r;
        a[j + 3] = y0i - y2i;
        a[j1] = x0r - x2r;
        a[j1 + 1] = x0i + x2i;
        a[j1 + 2] = y0r - y2r;
        a[j1 + 3] = y0i + y2i;
        x0r = x1r + x3i;
        x0i = x1i + x3r;
        a[j2] = wk1r * x0r - wk1i * x0i;
        a[j2 + 1] = wk1r * x0i + wk1i * x0r;
        x0r = y1r + y3i;
        x0i = y1i + y3r;
        a[j2 + 2] = wd1r * x0r - wd1i * x0i;
        a[j2 + 3] = wd1r * x0i + wd1i * x0r;
        x0r = x1r - x3i;
        x0i = x1i - x3r;
        a[j3] = wk3r * x0r + wk3i * x0i;
        a[j3 + 1] = wk3r * x0i - wk3i * x0r;
        x0r = y1r - y3i;
        x0i = y1i - y3r;
        a[j3 + 2] = wd3r * x0r + wd3i * x0i;
        a[j3 + 3] = wd3r * x0i - wd3i * x0r;
        j0 = m - j;
        j1 = j0 + m;
        j2 = j1 + m;
        j3 = j2 + m;
        x0r = a[j0] + a[j2];
        x0i = -a[j0 + 1] - a[j2 + 1];
        x1r = a[j0] - a[j2];
        x1i = -a[j0 + 1] + a[j2 + 1];
        y0r = a[j0 - 2] + a[j2 - 2];
        y0i = -a[j0 - 1] - a[j2 - 1];
        y1r = a[j0 - 2] - a[j2 - 2];
        y1i = -a[j0 - 1] + a[j2 - 1];
        x2r = a[j1] + a[j3];
        x2i = a[j1 + 1] + a[j3 + 1];
        x3r = a[j1] - a[j3];
        x3i = a[j1 + 1] - a[j3 + 1];
        y2r = a[j1 - 2] + a[j3 - 2];
        y2i = a[j1 - 1] + a[j3 - 1];
        y3r = a[j1 - 2] - a[j3 - 2];
        y3i = a[j1 - 1] - a[j3 - 1];
        a[j0] = x0r + x2r;
        a[j0 + 1] = x0i - x2i;
        a[j0 - 2] = y0r + y2r;
        a[j0 - 1] = y0i - y2i;
        a[j1] = x0r - x2r;
        a[j1 + 1] = x0i + x2i;
        a[j1 - 2] = y0r - y2r;
        a[j1 - 1] = y0i + y2i;
        x0r = x1r + x3i;
        x0i = x1i + x3r;
        a[j2] = wk1i * x0r - wk1r * x0i;
        a[j2 + 1] = wk1i * x0i + wk1r * x0r;
        x0r = y1r + y3i;
        x0i = y1i + y3r;
        a[j2 - 2] = wd1i * x0r - wd1r * x0i;
        a[j2 - 1] = wd1i * x0i + wd1r * x0r;
        x0r = x1r - x3i;
        x0i = x1i - x3r;
        a[j3] = wk3i * x0r + wk3r * x0i;
        a[j3 + 1] = wk3i * x0i - wk3r * x0r;
        x0r = y1r - y3i;
        x0i = y1i - y3r;
        a[j3 - 2] = wd3i * x0r + wd3r * x0i;
        a[j3 - 1] = wd3i * x0i - wd3r * x0r;
    }
    wk1r = csc1 * (wd1r + wn4r);
    wk1i = csc1 * (wd1i + wn4r);
    wk3r = csc3 * (wd3r - wn4r);
    wk3i = csc3 * (wd3i - wn4r);
    j0 = mh;
    j1 = j0 + m;
    j2 = j1 + m;
    j3 = j2 + m;
    x0r = a[j0 - 2] + a[j2 - 2];
    x0i = -a[j0 - 1] - a[j2 - 1];
    x1r = a[j0 - 2] - a[j2 - 2];
    x1i = -a[j0 - 1] + a[j2 - 1];
    x2r = a[j1 - 2] + a[j3 - 2];
    x2i = a[j1 - 1] + a[j3 - 1];
    x3r = a[j1 - 2] - a[j3 - 2];
    x3i = a[j1 - 1] - a[j3 - 1];
    a[j0 - 2] = x0r + x2r;
    a[j0 - 1] = x0i - x2i;
    a[j1 - 2] = x0r - x2r;
    a[j1 - 1] = x0i + x2i;
    x0r = x1r + x3i;
    x0i = x1i + x3r;
    a[j2 - 2] = wk1r * x0r - wk1i * x0i;
    a[j2 - 1] = wk1r * x0i + wk1i * x0r;
    x0r = x1r - x3i;
    x0i = x1i - x3r;
    a[j3 - 2] = wk3r * x0r + wk3i * x0i;
    a[j3 - 1] = wk3r * x0i - wk3i * x0r;
    x0r = a[j0] + a[j2];
    x0i = -a[j0 + 1] - a[j2 + 1];
    x1r = a[j0] - a[j2];
    x1i = -a[j0 + 1] + a[j2 + 1];
    x2r = a[j1] + a[j3];
    x2i = a[j1 + 1] + a[j3 + 1];
    x3r = a[j1] - a[j3];
    x3i = a[j1 + 1] - a[j3 + 1];
    a[j0] = x0r + x2r;
    a[j0 + 1] = x0i - x2i;
    a[j1] = x0r - x2r;
    a[j1 + 1] = x0i + x2i;
    x0r = x1r + x3i;
    x0i = x1i + x3r;
    a[j2] = wn4r * (x0r - x0i);
    a[j2 + 1] = wn4r * (x0i + x0r);
    x0r = x1r - x3i;
    x0i = x1i - x3r;
    a[j3] = -wn4r * (x0r + x0i);
    a[j3 + 1] = -wn4r * (x0i - x0r);
    x0r = a[j0 + 2] + a[j2 + 2];
    x0i = -a[j0 + 3] - a[j2 + 3];
    x1r = a[j0 + 2] - a[j2 + 2];
    x1i = -a[j0 + 3] + a[j2 + 3];
    x2r = a[j1 + 2] + a[j3 + 2];
    x2i = a[j1 + 3] + a[j3 + 3];
    x3r = a[j1 + 2] - a[j3 + 2];
    x3i = a[j1 + 3] - a[j3 + 3];
    a[j0 + 2] = x0r + x2r;
    a[j0 + 3] = x0i - x2i;
    a[j1 + 2] = x0r - x2r;
    a[j1 + 3] = x0i + x2i;
    x0r = x1r + x3i;
    x0i = x1i + x3r;
    a[j2 + 2] = wk1i * x0r - wk1r * x0i;
    a[j2 + 3] = wk1i * x0i + wk1r * x0r;
    x0r = x1r - x3i;
    x0i = x1i - x3r;
    a[j3 + 2] = wk3i * x0r + wk3r * x0i;
    a[j3 + 3] = wk3i * x0i - wk3r * x0r;
}

static void cftb040(float *a)
{
    float x0r, x0i, x1r, x1i, x2r, x2i, x3r, x3i;
    
    x0r = a[0] + a[4];
    x0i = a[1] + a[5];
    x1r = a[0] - a[4];
    x1i = a[1] - a[5];
    x2r = a[2] + a[6];
    x2i = a[3] + a[7];
    x3r = a[2] - a[6];
    x3i = a[3] - a[7];
    a[0] = x0r + x2r;
    a[1] = x0i + x2i;
    a[2] = x1r + x3i;
    a[3] = x1i - x3r;
    a[4] = x0r - x2r;
    a[5] = x0i - x2i;
    a[6] = x1r - x3i;
    a[7] = x1i + x3r;
}

static void cftbsub(int n, float *a, int *ip, int nw, float *w)
{
    void bitrv2conj(int n, int *ip, float *a);
    void bitrv216neg(float *a);
    void bitrv208neg(float *a);
    void cftb1st(int n, float *a, float *w);
    void cftrec4(int n, float *a, int nw, float *w);
    void cftleaf(int n, int isplt, float *a, int nw, float *w);
    void cftfx41(int n, float *a, int nw, float *w);
    void cftf161(float *a, float *w);
    void cftf081(float *a, float *w);
    void cftb040(float *a);
    void cftx020(float *a);
#ifdef USE_CDFT_THREADS
    void cftrec4_th(int n, float *a, int nw, float *w);
#endif /* USE_CDFT_THREADS */
    
    if (n > 8) {
        if (n > 32) {
            cftb1st(n, a, &w[nw - (n >> 2)]);
#ifdef USE_CDFT_THREADS
            if (n > CDFT_THREADS_BEGIN_N) {
                cftrec4_th(n, a, nw, w);
            } else 
#endif /* USE_CDFT_THREADS */
            if (n > 512) {
                cftrec4(n, a, nw, w);
            } else if (n > 128) {
                cftleaf(n, 1, a, nw, w);
            } else {
                cftfx41(n, a, nw, w);
            }
            bitrv2conj(n, ip, a);
        } else if (n == 32) {
            cftf161(a, &w[nw - 8]);
            bitrv216neg(a);
        } else {
            cftf081(a, w);
            bitrv208neg(a);
        }
    } else if (n == 8) {
        cftb040(a);
    } else if (n == 4) {
        cftx020(a);
    }
}

static void rftfsub(int n, float *a, int nc, float *c)
{
    int j, k, kk, ks, m;
    float wkr, wki, xr, xi, yr, yi;
    
    m = n >> 1;
    ks = 2 * nc / m;
    kk = 0;
    for (j = 2; j < m; j += 2) {
        k = n - j;
        kk += ks;
        wkr = 0.5 - c[nc - kk];
        wki = c[kk];
        xr = a[j] - a[k];
        xi = a[j + 1] + a[k + 1];
        yr = wkr * xr - wki * xi;
        yi = wkr * xi + wki * xr;
        a[j] -= yr;
        a[j + 1] -= yi;
        a[k] += yr;
        a[k + 1] -= yi;
    }
}

static void rftbsub(int n, float *a, int nc, float *c)
{
    int j, k, kk, ks, m;
    float wkr, wki, xr, xi, yr, yi;
    
    m = n >> 1;
    ks = 2 * nc / m;
    kk = 0;
    for (j = 2; j < m; j += 2) {
        k = n - j;
        kk += ks;
        wkr = 0.5 - c[nc - kk];
        wki = c[kk];
        xr = a[j] - a[k];
        xi = a[j + 1] + a[k + 1];
        yr = wkr * xr + wki * xi;
        yi = wkr * xi - wki * xr;
        a[j] -= yr;
        a[j + 1] -= yi;
        a[k] += yr;
        a[k + 1] -= yi;
    }
}

static void rdft(int n, int isgn, float *a, int *ip, float *w)
{
    void makewt(int nw, int *ip, float *w);
    void makect(int nc, int *ip, float *c);
    void cftfsub(int n, float *a, int *ip, int nw, float *w);
    void cftbsub(int n, float *a, int *ip, int nw, float *w);
    void rftfsub(int n, float *a, int nc, float *c);
    void rftbsub(int n, float *a, int nc, float *c);
    int nw, nc;
    float xi;
    
    nw = ip[0];
    if (n > (nw << 2)) {
        nw = n >> 2;
        makewt(nw, ip, w);
    }
    nc = ip[1];
    if (n > (nc << 2)) {
        nc = n >> 2;
        makect(nc, ip, w + nw);
    }
    if (isgn >= 0) {
        if (n > 4) {
            cftfsub(n, a, ip, nw, w);
            rftfsub(n, a, nc, w + nw);
        } else if (n == 4) {
            cftfsub(n, a, ip, nw, w);
        }
        xi = a[0] - a[1];
        a[0] += a[1];
        a[1] = xi;
    } else {
        a[1] = 0.5 * (a[0] - a[1]);
        a[0] -= a[1];
        if (n > 4) {
            rftbsub(n, a, nc, w + nw);
            cftbsub(n, a, ip, nw, w);
        } else if (n == 4) {
            cftbsub(n, a, ip, nw, w);
        }
    }
}

// input array (any shape >= 1D)
// output array (shape = input.shape.replace(axis, n).insert(0,2))
// d0 = input.shape.step(axis)
// d1 = input.shape.size(axis)
// d2 = input.shape.slot(axis)
static inline void rdft_ndim_f32(
    const float* restrict input, 
    float* restrict output, 
    int d0, int d1, int d2,
    int* restrict temp_ip, float* restrict temp_w, float* restrict temp_a)
{
    void rdft(int n, int isgn, float* a, int* ip, float* w);

    int d3 = d0 * d1;
    int d_out = (d1 >> 1) + 1;

    for (int k = 0; k < d2; k++)
    {
        int dk = k * d3;
        int dm = k * 2 * d_out * d0;
        for (int i = 0; i < d0; i++)
        {                	           
            for (int j = 0; j < d1; j++)
            {
                temp_a[j] = input[dk + j * d0 + i];
            }
            rdft(d1, 1, temp_a, temp_ip, temp_w);

            for (int m = 2; m < d1; m+=2)
            {
                int index = (m * d0) + 2 * i + dm;
                output[index] = temp_a[m];
                output[index + 1] = -temp_a[m + 1];
            }
            int beta = dm + 2 * i;
            output[beta] = temp_a[0];
            output[beta + 1] = 0;
            output[beta + d3] = temp_a[1];
            output[beta + d3 + 1] = 0;
        }
    }
}

static inline void pow_f32(const float* restrict x, int count, float exponent, float* restrict result)
{
	for (int i = 0; i < count; i++) {
		*result++ = powf(*x++, exponent);
	}
}

static inline float __sum_f32(const float* restrict input, int step, int count)
{
	float sum = 0;
	for (int j = 0; j < count; j++) {
		sum += input[j * step];
	}
	return sum;
}

// input array (any shape >= 2D)
// output array (same shape as input array except with axis removed)
// d0 = input.shape.step(axis)
// d1 = input.shape.size(axis)
// d2 = input.shape.slot(axis)
static inline void sum_f32(const float* restrict input, const int step, const int size, const int slot, float* restrict output)
{
	const int full_step = step * size;

	for (int j = 0; j < slot; j++) {
		const int j3 = j * full_step;
		const int j0 = j * step;
		for (int i = 0; i < step; i++) {
			output[i + j0] = __sum_f32(input + i + j3, step, size);
		}
	}
}

static inline float __mel_f32(const float* restrict input, const int* restrict filter_points, int filter)
{
	int n0 = filter_points[filter];
	int n1 = filter_points[filter+1];
	int n2 = filter_points[filter+2];
	int c0 = n1 - n0;
	int c1 = n2 - n1;
	float sum = 0;
	
	for (int i = 0; i <= c0; i++) {
		float rate = i / (float)c0;
		float value = input[i + n0];
		sum += value * rate;
	}

	for (int i = 1; i <= c1; i++) {
		float rate = i / (float)c1;
		float value = input[i + n1];
		sum += value * (1.0 - rate);
	}

	return sum;
}

// input array (any shape >= 1D)
// output array (same shape as input array except with 0 replaced with num_filter)
// size = input.shape.size(0)
// slot = input.shape.slot(0)
static inline void mel_f32(const float* restrict input, const int* restrict filter_points, int size, int slot, int num_filter, float* restrict output)
{	
	for (int k = 0; k < slot; k++) {
		const float *ip = input + k * size;
		for (int i = 0; i < num_filter; i++) {
			*output++ = __mel_f32(ip, filter_points, i);
		}
	}
}

static inline void loge_f32(const float* restrict x, int count, float* restrict result)
{
	for (int i = 0; i < count; i++) {
		*result++ = logf(*x++);
	}
}

/**
 * Enqueue handle->input_size values from given *data pointer to internal window buffer.
 *
 * @param handle Pointer to an initialized handle.
 * @param data Data to enqueue.
 * @return IPWIN_RET_SUCCESS (0) or IPWIN_RET_NOMEM (-2) if internal buffer is out of memory.
 */
static inline int fixwin_enqueuef32(void* restrict handle, const void* restrict data)
{
	fixwin_t* fep = (fixwin_t*)handle;

	if (cbuffer_enqueue(&fep->data_buffer, data, fep->input_size) != 0)
		return IPWIN_RET_NOMEM;

	return IPWIN_RET_SUCCESS;
}

static inline float mac_f32(const float* restrict a, const float* restrict b, int count)
{
	float sum = 0;
	for (int i = 0; i < count; i++) {
		sum += *a++ * *b++;
	}
	return sum;
}

static inline void conv1d_flat_f32(
	const float* restrict input,
	const float* restrict weight,
	float* restrict output,
	int top,
	int bottom,
	int n_output_rows,
	int filters,
	int strides,
	int kernel_size)
{
	for (int i = 0; i < n_output_rows; i++) {
		const float* wp = weight;		// Weight matrix
		const float* bp = input;		// Input matrix
		const int step = i * strides;	// Row size
		int len = kernel_size;			// Normally do one kernel

		int skip = top - step;			// Pad top?
		if (skip > 0) {
			len -= skip;				// Trim kernel length
			wp += skip;					// Advance kernel
		}
		else {						// No top padding,
			bp -= skip;					// Rollback input
		}

		skip = step + len - bottom;		// Pad bottom?
		if (skip > 0)
			len -= skip;				// Just cut the kernel at end

		float* op = output + i * filters;
		for (int j = 0; j < filters; j++) {
			*op++ = mac_f32(wp + j * kernel_size, bp, len);
		}
	}
}

static inline void add_f32(
	const float* restrict a,
	const float* restrict b,
	int l, int g1, int m, int g2, int r,
	float* restrict output)
{
	int index = 0;
	for (int x = 0; x < l; x++) {
		for (int i = 0; i < g1; i++) {
			for (int y = 0; y < m; y++) {
				for (int j = 0; j < g2; j++) {
					for (int z = 0; z < r; z++) {
						output[index] = a[index] + b[x * m * r + y * r + z];
						index++;
					}
				}
			}
		}
	}
}

static inline void relu_f32(const float* restrict x, int count, float* restrict result)
{
	for (int i = 0; i < count; i++) {
		const float value = *x++;
		*result++ = value > 0 ? value : 0;
	}
}

static inline float maxpool1d_f32_max(const float *restrict x, int ncols, int pool_size)
{
    float max = -FLT_MAX;
    for (int i = 0; i < pool_size; i++) {
        const float value = *(x + i * ncols);
        if (value > max)
            max = value;
    }
    return max;
}

static inline void maxpool1d_f32_row(const float* restrict x, int pool_size, int ncols, float* restrict result)
{
    for (int i = 0; i < ncols; i++) {
        const float* xp = x + i;
        *result++ = maxpool1d_f32_max(xp, ncols, pool_size);
    }
}

static inline void maxpool1d_valid_f32(
    const float* restrict input,
    int pool_size,
    int strides,
    int ncols,
    int n_output_rows,
    float* restrict result)
{
    int input_pointer_step = ncols * strides;

    for (int i = 0; i < n_output_rows; i++) {
        const float* input_current = input + (i * input_pointer_step);
        float* rp = result + (i * ncols);
        maxpool1d_f32_row(input_current, pool_size, ncols, rp);
    }
}

static inline float _globav1d_f32_mean(const float *restrict x, int nchannel, int nsteps)
{
	float mean = 0.0;
	for (int i = 0; i < nsteps; i++) {
		const float value = *(x + i * nchannel);
		mean = mean + value;
	}
	mean = mean/(float)nsteps;
	return mean;
}

static inline void globav1d_f32(const float *restrict x, int nsteps, int nchannel, float *restrict result)
{
	// Loop over all channels
	for (int i = 0; i < nchannel; i++) {
		const float* xp = x + i;
		*result++ = _globav1d_f32_mean(xp, nchannel, nsteps);
	}
}

static inline void dott_f32(const float *restrict a, const float *restrict b, float *restrict out, int d0, int d1, int d2)
{
	for (int i = 0; i < d2; i++) {
		float* op = out;
		for (int j = 0; j < d1; j++) {
			*op++ = mac_f32(a + j * d0, b, d0);
		}
		out += d1;
		b += d0;
	}
}

static inline void softmax_f32(const float* restrict x, int count, float* restrict result)
{
	float sum = 0;
	for (int i = 0; i < count; i++) {
		float value = expf(x[i]);
		sum += value;
		result[i] = value;
	}
	for (int i = 0; i < count; i++) {
		result[i] /= sum;
	}
}

/**
* Initializes a fixwin sampler handle.
*
* @param handle Pointer to a preallocated memory area of fixwin_handle_size() bytes to initialize.
*
* @param input_size Number of bytes to enqueue.
* @param window_count Number of items (of size input_size) in each window
*/
static inline void fixwin_initf32(void* restrict handle, int input_size, int window_count)
{
	fixwin_t* fep = (fixwin_t*)handle;
	fep->input_size = input_size;
	fep->window_count = window_count;

	char* mem = ((char*)handle) + sizeof(fixwin_t);

	int data_buffer = input_size * window_count;
	
	cbuffer_init(&fep->data_buffer, mem, data_buffer);
}

#define __RETURN_ERROR(_exp) do { int __ret = (_exp); if(__ret < 0) return __ret; } while(0)
#define __RETURN_ERROR_BREAK_EMPTY(_exp) {  int __ret = (_exp); if(__ret == -1) break; if(__ret < 0) return __ret;  } 

int VOICE_dequeue(float *restrict data_out) {    
    while(1) {
        __RETURN_ERROR_BREAK_EMPTY(fixwin_dequeuef32(_K3, _K2, 256));
        hannmul_f32(_K2, _K4, _K5, 512, 1);
        rdft_ndim_f32(_K5, _K6, 1, 512, 1, _K7, _K8, _K9);
        pow_f32(_K6, 514, 2, _K10);
        sum_f32(_K10, 1, 2, 257, _K11);
        mel_f32(_K11, _K12, 257, 1, 26, _K13);
        loge_f32(_K13, 26, _K14);
        __RETURN_ERROR_BREAK_EMPTY(fixwin_enqueuef32(_K16, _K14));
    }
    __RETURN_ERROR(fixwin_dequeuef32(_K16, _K15, 16));
    conv1d_flat_f32(_K15, _K18, _K17, 26, 3276, 63, 16, 52, 78);
    add_f32(_K17, _K21, 1, 1, 1, 63, 16, _K19);
    relu_f32(_K19, 1008, _K23);
    conv1d_flat_f32(_K23, _K25, _K24, 16, 1024, 63, 32, 16, 48);
    relu_f32(_K24, 2016, _K26);
    conv1d_flat_f32(_K26, _K28, _K27, 32, 2048, 63, 32, 32, 96);
    add_f32(_K27, _K31, 1, 1, 1, 63, 32, _K29);
    relu_f32(_K29, 2016, _K33);
    maxpool1d_valid_f32(_K33, 2, 2, 32, 31, _K35);
    conv1d_flat_f32(_K35, _K37, _K36, 32, 1024, 31, 32, 32, 96);
    relu_f32(_K36, 992, _K38);
    conv1d_flat_f32(_K38, _K40, _K39, 32, 1024, 31, 32, 32, 96);
    add_f32(_K39, _K43, 1, 1, 1, 31, 32, _K41);
    relu_f32(_K41, 992, _K45);
    maxpool1d_valid_f32(_K45, 2, 2, 32, 15, _K47);
    globav1d_f32(_K47, 15, 32, _K48);
    dott_f32(_K49, _K48, _K50, 32, 11, 1);
    add_f32(_K50, _K51, 1, 1, 1, 1, 11, _K52);
    softmax_f32(_K52, 11, data_out);
    return 0;
}

int VOICE_enqueue(const float *restrict data_in) {    
    __RETURN_ERROR(fixwin_enqueuef32(_K3, data_in));
    return 0;
}

void VOICE_init(void) {    
    fixwin_initf32(_K3, 4, 512);
    fixwin_initf32(_K16, 104, 125);
}

