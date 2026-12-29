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

#ifndef _IMAI_VOICECOMMAND_H_
#define _IMAI_VOICECOMMAND_H_
#ifdef _MSC_VER
#pragma once
#endif

#include <stdint.h>

typedef struct {    
    char *name;
    double TP; // True Positive or Correct Positive Prediction
    double FN; // False Negative or Incorrect Negative Prediction
    double FP; // False Positive or Incorrect Positive Prediction
    double TN; // True Negative or Correct Negative Prediction
    double TPR; // True Positive Rate or Sensitivity, Recall
    double TNR; // True Negative Rate or Specificity, Selectivity
    double PPV; // Positive Predictive Value or Precision
    double NPV; // Negative Predictive Value
    double FNR; // False Negative Rate or Miss Rate
    double FPR; // False Positive Rate or Fall-Out
    double FDR; // False Discovery Rate
    double FOR; // False Omission Rate
    double F1S; // F1 Score
} IMAI_stats;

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


#define IMAI_TEST_AVG_ACC 0.5790766208251473 // Accuracy
#define IMAI_TEST_AVG_F1S 0.6165455015255027 // F1 Score

#define IMAI_TEST_STATS { \
 {name: "unlabeled", TP: 7, FN: 126, FP: 37, TN: 1866, TPR: 0.0526315789473, TNR: 0.9805570152390, PPV: 0.1590909090909, NPV: 0.9367469879518, FNR: 0.9473684210526, FPR: 0.0194429847609, FDR: 0.8409090909090, FOR: 0.0632530120481, F1S: 0.0790960451977, }, \
 {name: "background...", TP: 95, FN: 12, FP: 250, TN: 1679, TPR: 0.8878504672897, TNR: 0.8703991705546, PPV: 0.2753623188405, NPV: 0.9929036073329, FNR: 0.1121495327102, FPR: 0.1296008294453, FDR: 0.7246376811594, FOR: 0.0070963926670, F1S: 0.4203539823008, }, \
 {name: "flashlight_on", TP: 66, FN: 7, FP: 226, TN: 1737, TPR: 0.9041095890410, TNR: 0.8848700967906, PPV: 0.2260273972602, NPV: 0.9959862385321, FNR: 0.0958904109589, FPR: 0.1151299032093, FDR: 0.7739726027397, FOR: 0.0040137614678, F1S: 0.3616438356164, }, \
 {name: "weather", TP: 28, FN: 30, FP: 2, TN: 1976, TPR: 0.4827586206896, TNR: 0.9989888776541, PPV: 0.9333333333333, NPV: 0.9850448654037, FNR: 0.5172413793103, FPR: 0.0010111223458, FDR: 0.0666666666666, FOR: 0.0149551345962, F1S: 0.6363636363636, }, \
 {name: "sos", TP: 61, FN: 9, FP: 5, TN: 1961, TPR: 0.8714285714285, TNR: 0.9974567650050, PPV: 0.9242424242424, NPV: 0.9954314720812, FNR: 0.1285714285714, FPR: 0.0025432349949, FDR: 0.0757575757575, FOR: 0.0045685279187, F1S: 0.8970588235294, }, \
 {name: "unknown_sp...", TP: 658, FN: 587, FP: 23, TN: 768, TPR: 0.5285140562248, TNR: 0.9709228824273, PPV: 0.9662261380323, NPV: 0.5667896678966, FNR: 0.4714859437751, FPR: 0.0290771175726, FDR: 0.0337738619676, FOR: 0.4332103321033, F1S: 0.6832814122533, }, \
 {name: "music", TP: 41, FN: 33, FP: 4, TN: 1958, TPR: 0.5540540540540, TNR: 0.9979612640163, PPV: 0.9111111111111, NPV: 0.9834254143646, FNR: 0.4459459459459, FPR: 0.0020387359836, FDR: 0.0888888888888, FOR: 0.0165745856353, F1S: 0.6890756302521, }, \
 {name: "scan", TP: 38, FN: 27, FP: 6, TN: 1965, TPR: 0.5846153846153, TNR: 0.9969558599695, PPV: 0.8636363636363, NPV: 0.9864457831325, FNR: 0.4153846153846, FPR: 0.0030441400304, FDR: 0.1363636363636, FOR: 0.0135542168674, F1S: 0.6972477064220, }, \
 {name: "lock_device", TP: 61, FN: 7, FP: 10, TN: 1958, TPR: 0.8970588235294, TNR: 0.9949186991869, PPV: 0.8591549295774, NPV: 0.9964376590330, FNR: 0.1029411764705, FPR: 0.0050813008130, FDR: 0.1408450704225, FOR: 0.0035623409669, F1S: 0.8776978417266, }, \
 {name: "take_picture", TP: 68, FN: 9, FP: 225, TN: 1734, TPR: 0.8831168831168, TNR: 0.8851454823889, PPV: 0.2320819112627, NPV: 0.9948364888123, FNR: 0.1168831168831, FPR: 0.1148545176110, FDR: 0.7679180887372, FOR: 0.0051635111876, F1S: 0.3675675675675, }, \
 {name: "paradox", TP: 56, FN: 10, FP: 69, TN: 1901, TPR: 0.8484848484848, TNR: 0.9649746192893, PPV: 0.448, NPV: 0.9947671376242, FNR: 0.1515151515151, FPR: 0.0350253807106, FDR: 0.552, FOR: 0.0052328623757, F1S: 0.5863874345549, }, \
}

#ifdef IMAI_STATS_ENABLED
static const IMAI_stats IMAI_test_stats[] = IMAI_TEST_STATS;
#endif

/*
* Tensorflow Train Set
* 
* (ACC) Accuracy 91.147 %
* (F1S) F1 Score 90.000 %
* 
* Name of class                                               unlabeled  background_n...    flashlight_on      lock_device            music          paradox             scan              sos     take_picture   unknown_speech          weather
* (TP) True Positive or Correct Positive Prediction                 106             1329              393              238              217              498              231              222              241             1340              199
* (FN) False Negative or Incorrect Negative Prediction              287                1               30                0               65               45               12                4                0               33               10
* (FP) False Positive or Incorrect Positive Prediction               12              360                7               17                9               15               24                4               30                1                8
* (TN) True Negative or Correct Negative Prediction                5096             3811             5071             5246             5210             4943             5234             5271             5230             4127             5284
* (TPR) True Positive Rate or Sensitivity, Recall               26.97 %          99.92 %          92.91 %         100.00 %          76.95 %          91.71 %          95.06 %          98.23 %         100.00 %          97.60 %          95.22 %
* (TNR) True Negative Rate or Specificity, Selectivity          99.77 %          91.37 %          99.86 %          99.68 %          99.83 %          99.70 %          99.54 %          99.92 %          99.43 %          99.98 %          99.85 %
* (PPV) Positive Predictive Value or Precision                  89.83 %          78.69 %          98.25 %          93.33 %          96.02 %          97.08 %          90.59 %          98.23 %          88.93 %          99.93 %          96.14 %
* (NPV) Negative Predictive Value                               94.67 %          99.97 %          99.41 %         100.00 %          98.77 %          99.10 %          99.77 %          99.92 %         100.00 %          99.21 %          99.81 %
* (FNR) False Negative Rate or Miss Rate                        73.03 %           0.08 %           7.09 %           0.00 %          23.05 %           8.29 %           4.94 %           1.77 %           0.00 %           2.40 %           4.78 %
* (FPR) False Positive Rate or Fall-Out                          0.23 %           8.63 %           0.14 %           0.32 %           0.17 %           0.30 %           0.46 %           0.08 %           0.57 %           0.02 %           0.15 %
* (FDR) False Discovery Rate                                    10.17 %          21.31 %           1.75 %           6.67 %           3.98 %           2.92 %           9.41 %           1.77 %          11.07 %           0.07 %           3.86 %
* (FOR) False Omission Rate                                      5.33 %           0.03 %           0.59 %           0.00 %           1.23 %           0.90 %           0.23 %           0.08 %           0.00 %           0.79 %           0.19 %
* (F1S) F1 Score                                                41.49 %          88.04 %          95.50 %          96.55 %          85.43 %          94.32 %          92.77 %          98.23 %          94.14 %          98.75 %          95.67 %
*/


#define IMAI_TRAIN_AVG_ACC 0.9114706417015088 // Accuracy
#define IMAI_TRAIN_AVG_F1S 0.9000041655243448 // F1 Score

#define IMAI_TRAIN_STATS { \
 {name: "unlabeled", TP: 106, FN: 287, FP: 12, TN: 5096, TPR: 0.2697201017811, TNR: 0.9976507439310, PPV: 0.8983050847457, NPV: 0.9466840052015, FNR: 0.7302798982188, FPR: 0.0023492560689, FDR: 0.1016949152542, FOR: 0.0533159947984, F1S: 0.4148727984344, }, \
 {name: "background...", TP: 1329, FN: 1, FP: 360, TN: 3811, TPR: 0.9992481203007, TNR: 0.9136897626468, PPV: 0.7868561278863, NPV: 0.9997376705141, FNR: 0.0007518796992, FPR: 0.0863102373531, FDR: 0.2131438721136, FOR: 0.0002623294858, F1S: 0.8804239814508, }, \
 {name: "flashlight_on", TP: 393, FN: 30, FP: 7, TN: 5071, TPR: 0.9290780141843, TNR: 0.9986215045293, PPV: 0.9825, NPV: 0.9941188002352, FNR: 0.0709219858156, FPR: 0.0013784954706, FDR: 0.0175, FOR: 0.0058811997647, F1S: 0.9550425273390, }, \
 {name: "weather", TP: 199, FN: 10, FP: 8, TN: 5284, TPR: 0.9521531100478, TNR: 0.9984882842025, PPV: 0.9613526570048, NPV: 0.9981110691348, FNR: 0.0478468899521, FPR: 0.0015117157974, FDR: 0.0386473429951, FOR: 0.0018889308651, F1S: 0.9567307692307, }, \
 {name: "sos", TP: 222, FN: 4, FP: 4, TN: 5271, TPR: 0.9823008849557, TNR: 0.9992417061611, PPV: 0.9823008849557, NPV: 0.9992417061611, FNR: 0.0176991150442, FPR: 0.0007582938388, FDR: 0.0176991150442, FOR: 0.0007582938388, F1S: 0.9823008849557, }, \
 {name: "unknown_sp...", TP: 1340, FN: 33, FP: 1, TN: 4127, TPR: 0.9759650400582, TNR: 0.9997577519379, PPV: 0.9992542878448, NPV: 0.9920673076923, FNR: 0.0240349599417, FPR: 0.0002422480620, FDR: 0.0007457121551, FOR: 0.0079326923076, F1S: 0.9874723655121, }, \
 {name: "music", TP: 217, FN: 65, FP: 9, TN: 5210, TPR: 0.7695035460992, TNR: 0.9982755317110, PPV: 0.9601769911504, NPV: 0.9876777251184, FNR: 0.2304964539007, FPR: 0.0017244682889, FDR: 0.0398230088495, FOR: 0.0123222748815, F1S: 0.8543307086614, }, \
 {name: "scan", TP: 231, FN: 12, FP: 24, TN: 5234, TPR: 0.9506172839506, TNR: 0.9954355268162, PPV: 0.9058823529411, NPV: 0.9977125428898, FNR: 0.0493827160493, FPR: 0.0045644731837, FDR: 0.0941176470588, FOR: 0.0022874571101, F1S: 0.9277108433734, }, \
 {name: "lock_device", TP: 238, FN: 0, FP: 17, TN: 5246, TPR: 1, TNR: 0.9967699030970, PPV: 0.9333333333333, NPV: 1, FNR: 0, FPR: 0.0032300969029, FDR: 0.0666666666666, FOR: 0, F1S: 0.9655172413793, }, \
 {name: "take_picture", TP: 241, FN: 0, FP: 30, TN: 5230, TPR: 1, TNR: 0.9942965779467, PPV: 0.8892988929889, NPV: 1, FNR: 0, FPR: 0.0057034220532, FDR: 0.1107011070110, FOR: 0, F1S: 0.94140625, }, \
 {name: "paradox", TP: 498, FN: 45, FP: 15, TN: 4943, TPR: 0.9171270718232, TNR: 0.9969745865268, PPV: 0.9707602339181, NPV: 0.9909783480352, FNR: 0.0828729281767, FPR: 0.0030254134731, FDR: 0.0292397660818, FOR: 0.0090216519647, F1S: 0.9431818181818, }, \
}

#ifdef IMAI_STATS_ENABLED
static const IMAI_stats IMAI_train_stats[] = IMAI_TRAIN_STATS;
#endif

/*
* Tensorflow Validation Set
* 
* (ACC) Accuracy 88.021 %
* (F1S) F1 Score 86.177 %
* 
* Name of class                                               unlabeled  background_n...    flashlight_on      lock_device            music          paradox             scan              sos     take_picture   unknown_speech          weather
* (TP) True Positive or Correct Positive Prediction                  11             1174               65               63               60               47               53               60               68               63               48
* (FN) False Negative or Incorrect Negative Prediction              117               58                1                1                8               13                0                4                2               27                2
* (FP) False Positive or Incorrect Positive Prediction                7               83               26                3                1                8               13                6               18               59                9
* (TN) True Negative or Correct Negative Prediction                1810              630             1853             1878             1876             1877             1879             1875             1857             1796             1886
* (TPR) True Positive Rate or Sensitivity, Recall                8.59 %          95.29 %          98.48 %          98.44 %          88.24 %          78.33 %         100.00 %          93.75 %          97.14 %          70.00 %          96.00 %
* (TNR) True Negative Rate or Specificity, Selectivity          99.61 %          88.36 %          98.62 %          99.84 %          99.95 %          99.58 %          99.31 %          99.68 %          99.04 %          96.82 %          99.53 %
* (PPV) Positive Predictive Value or Precision                  61.11 %          93.40 %          71.43 %          95.45 %          98.36 %          85.45 %          80.30 %          90.91 %          79.07 %          51.64 %          84.21 %
* (NPV) Negative Predictive Value                               93.93 %          91.57 %          99.95 %          99.95 %          99.58 %          99.31 %         100.00 %          99.79 %          99.89 %          98.52 %          99.89 %
* (FNR) False Negative Rate or Miss Rate                        91.41 %           4.71 %           1.52 %           1.56 %          11.76 %          21.67 %           0.00 %           6.25 %           2.86 %          30.00 %           4.00 %
* (FPR) False Positive Rate or Fall-Out                          0.39 %          11.64 %           1.38 %           0.16 %           0.05 %           0.42 %           0.69 %           0.32 %           0.96 %           3.18 %           0.47 %
* (FDR) False Discovery Rate                                    38.89 %           6.60 %          28.57 %           4.55 %           1.64 %          14.55 %          19.70 %           9.09 %          20.93 %          48.36 %          15.79 %
* (FOR) False Omission Rate                                      6.07 %           8.43 %           0.05 %           0.05 %           0.42 %           0.69 %           0.00 %           0.21 %           0.11 %           1.48 %           0.11 %
* (F1S) F1 Score                                                15.07 %          94.34 %          82.80 %          96.92 %          93.02 %          81.74 %          89.08 %          92.31 %          87.18 %          59.43 %          89.72 %
*/


#define IMAI_VALIDATION_AVG_ACC 0.8802056555269923 // Accuracy
#define IMAI_VALIDATION_AVG_F1S 0.8617678957191834 // F1 Score

#define IMAI_VALIDATION_STATS { \
 {name: "unlabeled", TP: 11, FN: 117, FP: 7, TN: 1810, TPR: 0.0859375, TNR: 0.9961474958723, PPV: 0.6111111111111, NPV: 0.9392838609237, FNR: 0.9140625, FPR: 0.0038525041276, FDR: 0.3888888888888, FOR: 0.0607161390762, F1S: 0.1506849315068, }, \
 {name: "background...", TP: 1174, FN: 58, FP: 83, TN: 630, TPR: 0.9529220779220, TNR: 0.8835904628330, PPV: 0.9339697692919, NPV: 0.9156976744186, FNR: 0.0470779220779, FPR: 0.1164095371669, FDR: 0.0660302307080, FOR: 0.0843023255813, F1S: 0.9433507432703, }, \
 {name: "flashlight_on", TP: 65, FN: 1, FP: 26, TN: 1853, TPR: 0.9848484848484, TNR: 0.9861628525811, PPV: 0.7142857142857, NPV: 0.9994606256742, FNR: 0.0151515151515, FPR: 0.0138371474188, FDR: 0.2857142857142, FOR: 0.0005393743257, F1S: 0.8280254777070, }, \
 {name: "weather", TP: 48, FN: 2, FP: 9, TN: 1886, TPR: 0.96, TNR: 0.9952506596306, PPV: 0.8421052631578, NPV: 0.9989406779661, FNR: 0.04, FPR: 0.0047493403693, FDR: 0.1578947368421, FOR: 0.0010593220338, F1S: 0.8971962616822, }, \
 {name: "sos", TP: 60, FN: 4, FP: 6, TN: 1875, TPR: 0.9375, TNR: 0.9968102073365, PPV: 0.9090909090909, NPV: 0.9978712080894, FNR: 0.0625, FPR: 0.0031897926634, FDR: 0.0909090909090, FOR: 0.0021287919105, F1S: 0.9230769230769, }, \
 {name: "unknown_sp...", TP: 63, FN: 27, FP: 59, TN: 1796, TPR: 0.7, TNR: 0.9681940700808, PPV: 0.5163934426229, NPV: 0.9851892484914, FNR: 0.3, FPR: 0.0318059299191, FDR: 0.4836065573770, FOR: 0.0148107515085, F1S: 0.5943396226415, }, \
 {name: "music", TP: 60, FN: 8, FP: 1, TN: 1876, TPR: 0.8823529411764, TNR: 0.9994672349493, PPV: 0.9836065573770, NPV: 0.9957537154989, FNR: 0.1176470588235, FPR: 0.0005327650506, FDR: 0.0163934426229, FOR: 0.0042462845010, F1S: 0.9302325581395, }, \
 {name: "scan", TP: 53, FN: 0, FP: 13, TN: 1879, TPR: 1, TNR: 0.9931289640591, PPV: 0.8030303030303, NPV: 1, FNR: 0, FPR: 0.0068710359408, FDR: 0.1969696969696, FOR: 0, F1S: 0.8907563025210, }, \
 {name: "lock_device", TP: 63, FN: 1, FP: 3, TN: 1878, TPR: 0.984375, TNR: 0.9984051036682, PPV: 0.9545454545454, NPV: 0.9994678020223, FNR: 0.015625, FPR: 0.0015948963317, FDR: 0.0454545454545, FOR: 0.0005321979776, F1S: 0.9692307692307, }, \
 {name: "take_picture", TP: 68, FN: 2, FP: 18, TN: 1857, TPR: 0.9714285714285, TNR: 0.9904, PPV: 0.7906976744186, NPV: 0.9989241527703, FNR: 0.0285714285714, FPR: 0.0096, FDR: 0.2093023255813, FOR: 0.0010758472296, F1S: 0.8717948717948, }, \
 {name: "paradox", TP: 47, FN: 13, FP: 8, TN: 1877, TPR: 0.7833333333333, TNR: 0.9957559681697, PPV: 0.8545454545454, NPV: 0.9931216931216, FNR: 0.2166666666666, FPR: 0.0042440318302, FDR: 0.1454545454545, FOR: 0.0068783068783, F1S: 0.8173913043478, }, \
}

#ifdef IMAI_STATS_ENABLED
static const IMAI_stats IMAI_validation_stats[] = IMAI_VALIDATION_STATS;
#endif

#define IMAI_API_QUEUE

// All symbols in order
#define IMAI_SYMBOL_MAP {"unlabeled", "background_noise", "flashlight_on", "weather", "sos", "unknown_speech", "music", "scan", "lock_device", "take_picture", "paradox"}

// Model GUID (16 bytes)
#define IMAI_MODEL_ID {0xad, 0x43, 0x06, 0xfa, 0x7a, 0xbb, 0xd4, 0x49, 0x8c, 0xb9, 0x81, 0xd1, 0xd3, 0x41, 0xc4, 0x98}

// First nibble is bit encoding, second nibble is number of bytes
#define IMAGINET_TYPES_NONE	(0x0)
#define IMAGINET_TYPES_FLOAT32	(0x14)
#define IMAGINET_TYPES_FLOAT64	(0x18)
#define IMAGINET_TYPES_INT8	(0x21)
#define IMAGINET_TYPES_INT16	(0x22)
#define IMAGINET_TYPES_INT32	(0x24)
#define IMAGINET_TYPES_INT64	(0x28)
#define IMAGINET_TYPES_QDYN8	(0x31)
#define IMAGINET_TYPES_QDYN16	(0x32)
#define IMAGINET_TYPES_QDYN32	(0x34)

// data_in [1] (4 bytes)
#define IMAI_DATA_IN_COUNT (1)
#define IMAI_DATA_IN_TYPE float
#define IMAI_DATA_IN_TYPE_ID IMAGINET_TYPES_FLOAT32
#define IMAI_DATA_IN_SCALE (1)
#define IMAI_DATA_IN_OFFSET (0)
#define IMAI_DATA_IN_IS_QUANTIZED (0)

// data_out [11] (44 bytes)
#define IMAI_DATA_OUT_COUNT (11)
#define IMAI_DATA_OUT_TYPE float
#define IMAI_DATA_OUT_TYPE_ID IMAGINET_TYPES_FLOAT32
#define IMAI_DATA_OUT_SCALE (1)
#define IMAI_DATA_OUT_OFFSET (0)
#define IMAI_DATA_OUT_IS_QUANTIZED (0)

#define IMAI_KEY_MAX (54)



// Return codes
#define IMAI_RET_SUCCESS 0
#define IMAI_RET_NODATA -1
#define IMAI_RET_NOMEM -2

// Exported methods
int VOICE_dequeue(float *restrict data_out);
int VOICE_enqueue(const float *restrict data_in);
void VOICE_init(void);

#endif /* _IMAI_VOICECOMMAND_H_ */
