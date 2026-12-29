/*
* DEEPCRAFT Studio 5.15.6769.0+d92e997555551ed1a2b08920ea94adfe0b7763cc
* Copyright © 2023- Imagimob AB, All Rights Reserved.
* 
* Generated at 12/14/2026 23:43:03 UTC. Any changes will be lost.
* 
* Model ID  f970a248-ae51-42cd-8e2f-f04443398e4e
* 
* Memory    Size                      Efficiency
* Buffers   30400 bytes (RAM)         84 %
* State     5008 bytes (RAM)          100 %
* Readonly  27532 bytes (Flash)       100 %
* 
* Backend              tensorflow
* Keras Version        2.15.0
* Backend Model Type   Sequential
* Backend Model Name   conv1d-small-balanced-3
* 
* Class Index | Symbol Label
* 0           | unlabeled
* 1           | normal
* 2           | fall
* 
* Layer                          Shape           Type       Function
* Sliding Window (data points)   [200,6]         float      dequeue
*    window_shape = [200,6]
*    stride = 60
*    buffer_multiplier = 1
* Contextual Window (Sliding Window) [200,6]         float      dequeue
*    contextual_length_sec = 2
*    prediction_freq = 10
* Input Layer                    [200,6]         float      dequeue
*    shape = [200,6]
* Convolution 1D                 [100,32]        float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 2
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,6,32]
* Batch Normalization            [100,32]        float      dequeue
*    epsilon = 0.001
*    trainable = True
*    scale = True
*    center = True
*    axis = 2
*    gamma = float[32]
*    beta = float[32]
*    mean = float[32]
*    variance = float[32]
* Activation                     [100,32]        float      dequeue
*    activation = relu
*    trainable = True
* Convolution 1D                 [100,32]        float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 1
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,32,32]
* Activation                     [100,32]        float      dequeue
*    activation = relu
*    trainable = True
* Convolution 1D                 [100,32]        float      dequeue
*    filters = 32
*    kernel_size = 3
*    dilation_rate = 1
*    strides = 1
*    padding = same
*    activation = linear
*    use_bias = False
*    trainable = True
*    weight = float[3,32,32]
* Batch Normalization            [100,32]        float      dequeue
*    epsilon = 0.001
*    trainable = True
*    scale = True
*    center = True
*    axis = 2
*    gamma = float[32]
*    beta = float[32]
*    mean = float[32]
*    variance = float[32]
* Activation                     [100,32]        float      dequeue
*    activation = relu
*    trainable = True
* Max pooling 1D                 [50,32]         float      dequeue
*    pool_size = 2
*    strides = 2
*    padding = valid
*    trainable = True
* Global average pooling 1D      [32]            float      dequeue
*    trainable = True
* Dense                          [3]             float      dequeue
*    units = 3
*    use_bias = True
*    activation = linear
*    trainable = True
*    weight = float[32,3]
*    bias = float[3]
* Activation                     [3]             float      dequeue
*    activation = softmax
*    trainable = True
* 
* Exported functions:
* 
* int FALL_dequeue(float *restrict data_out)
*    Description: Dequeue features. RET_SUCCESS (0) on success, RET_NODATA (-1) if no data is available, RET_NOMEM (-2) on internal memory error
*    Parameter data_out is Output of size float[3].
* 
* int FALL_enqueue(const float *restrict data_in)
*    Description: Enqueue features. Returns SUCCESS (0) on success, else RET_NOMEM (-2) when low on memory.
*    Parameter data_in is Input of size float[2,3].
* 
* void FALL_init(void)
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

#ifndef _IMAI_FALL_H_
#define _IMAI_FALL_H_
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
* (ACC) Accuracy 88.769 %
* (F1S) F1 Score 88.374 %
* 
* Name of class                                               unlabeled             fall           normal
* (TP) True Positive or Correct Positive Prediction                   0             1145             1068
* (FN) False Negative or Incorrect Negative Prediction               22              122              136
* (FP) False Positive or Incorrect Positive Prediction                0              137              143
* (TN) True Negative or Correct Negative Prediction                2471             1089             1146
* (TPR) True Positive Rate or Sensitivity, Recall                0.00 %          90.37 %          88.70 %
* (TNR) True Negative Rate or Specificity, Selectivity         100.00 %          88.83 %          88.91 %
* (PPV) Positive Predictive Value or Precision                 100.00 %          89.31 %          88.19 %
* (NPV) Negative Predictive Value                               99.12 %          89.93 %          89.39 %
* (FNR) False Negative Rate or Miss Rate                       100.00 %           9.63 %          11.30 %
* (FPR) False Positive Rate or Fall-Out                          0.00 %          11.17 %          11.09 %
* (FDR) False Discovery Rate                                   100.00 %          10.69 %          11.81 %
* (FOR) False Omission Rate                                      0.88 %          10.07 %          10.61 %
* (F1S) F1 Score                                                 0.00 %          89.84 %          88.45 %
*/


#define IMAI_TEST_AVG_ACC 0.8876855194544725 // Accuracy
#define IMAI_TEST_AVG_F1S 0.8837410394626641 // F1 Score

#define IMAI_TEST_STATS { \
 {name: "unlabeled", TP: 0, FN: 22, FP: 0, TN: 2471, TPR: 0, TNR: 1, PPV: 1, NPV: 0.9911752908142, FNR: 1, FPR: 0, FDR: 1, FOR: 0.0088247091857, F1S: 0, }, \
 {name: "normal", TP: 1068, FN: 136, FP: 143, TN: 1146, TPR: 0.8870431893687, TNR: 0.8890612878200, PPV: 0.8819157720891, NPV: 0.8939157566302, FNR: 0.1129568106312, FPR: 0.1109387121799, FDR: 0.1180842279108, FOR: 0.1060842433697, F1S: 0.8844720496894, }, \
 {name: "fall", TP: 1145, FN: 122, FP: 137, TN: 1089, TPR: 0.9037095501183, TNR: 0.8882544861337, PPV: 0.8931357254290, NPV: 0.8992568125516, FNR: 0.0962904498816, FPR: 0.1117455138662, FDR: 0.1068642745709, FOR: 0.1007431874483, F1S: 0.8983915260886, }, \
}

#ifdef IMAI_STATS_ENABLED
static const IMAI_stats IMAI_test_stats[] = IMAI_TEST_STATS;
#endif

/*
* Tensorflow Train Set
* 
* (ACC) Accuracy 94.942 %
* (F1S) F1 Score 94.554 %
* 
* Name of class                                               unlabeled             fall           normal
* (TP) True Positive or Correct Positive Prediction                  26             3177             3404
* (FN) False Negative or Incorrect Negative Prediction               95               87              170
* (FP) False Positive or Incorrect Positive Prediction                7              223              122
* (TN) True Negative or Correct Negative Prediction                6831             3472             3263
* (TPR) True Positive Rate or Sensitivity, Recall               21.49 %          97.33 %          95.24 %
* (TNR) True Negative Rate or Specificity, Selectivity          99.90 %          93.96 %          96.40 %
* (PPV) Positive Predictive Value or Precision                  78.79 %          93.44 %          96.54 %
* (NPV) Negative Predictive Value                               98.63 %          97.56 %          95.05 %
* (FNR) False Negative Rate or Miss Rate                        78.51 %           2.67 %           4.76 %
* (FPR) False Positive Rate or Fall-Out                          0.10 %           6.04 %           3.60 %
* (FDR) False Discovery Rate                                    21.21 %           6.56 %           3.46 %
* (FOR) False Omission Rate                                      1.37 %           2.44 %           4.95 %
* (F1S) F1 Score                                                33.77 %          95.35 %          95.89 %
*/


#define IMAI_TRAIN_AVG_ACC 0.9494180198304354 // Accuracy
#define IMAI_TRAIN_AVG_F1S 0.9455429466747728 // F1 Score

#define IMAI_TRAIN_STATS { \
 {name: "unlabeled", TP: 26, FN: 95, FP: 7, TN: 6831, TPR: 0.2148760330578, TNR: 0.9989763088622, PPV: 0.7878787878787, NPV: 0.9862835691596, FNR: 0.7851239669421, FPR: 0.0010236911377, FDR: 0.2121212121212, FOR: 0.0137164308403, F1S: 0.3376623376623, }, \
 {name: "normal", TP: 3404, FN: 170, FP: 122, TN: 3263, TPR: 0.9524342473419, TNR: 0.9639586410635, PPV: 0.9653998865570, NPV: 0.9504806291872, FNR: 0.0475657526580, FPR: 0.0360413589364, FDR: 0.0346001134429, FOR: 0.0495193708127, F1S: 0.9588732394366, }, \
 {name: "fall", TP: 3177, FN: 87, FP: 223, TN: 3472, TPR: 0.9733455882352, TNR: 0.9396481732070, PPV: 0.9344117647058, NPV: 0.9755549311604, FNR: 0.0266544117647, FPR: 0.0603518267929, FDR: 0.0655882352941, FOR: 0.0244450688395, F1S: 0.9534813925570, }, \
}

#ifdef IMAI_STATS_ENABLED
static const IMAI_stats IMAI_train_stats[] = IMAI_TRAIN_STATS;
#endif

/*
* Tensorflow Validation Set
* 
* (ACC) Accuracy 82.081 %
* (F1S) F1 Score 79.703 %
* 
* Name of class                                               unlabeled             fall           normal
* (TP) True Positive or Correct Positive Prediction                   0             1143              955
* (FN) False Negative or Incorrect Negative Prediction              142              103              213
* (FP) False Positive or Incorrect Positive Prediction                0              298              160
* (TN) True Negative or Correct Negative Prediction                2414             1012             1228
* (TPR) True Positive Rate or Sensitivity, Recall                0.00 %          91.73 %          81.76 %
* (TNR) True Negative Rate or Specificity, Selectivity         100.00 %          77.25 %          88.47 %
* (PPV) Positive Predictive Value or Precision                 100.00 %          79.32 %          85.65 %
* (NPV) Negative Predictive Value                               94.44 %          90.76 %          85.22 %
* (FNR) False Negative Rate or Miss Rate                       100.00 %           8.27 %          18.24 %
* (FPR) False Positive Rate or Fall-Out                          0.00 %          22.75 %          11.53 %
* (FDR) False Discovery Rate                                   100.00 %          20.68 %          14.35 %
* (FOR) False Omission Rate                                      5.56 %           9.24 %          14.78 %
* (F1S) F1 Score                                                 0.00 %          85.08 %          83.66 %
*/


#define IMAI_VALIDATION_AVG_ACC 0.8208137715179968 // Accuracy
#define IMAI_VALIDATION_AVG_F1S 0.7970348215593372 // F1 Score

#define IMAI_VALIDATION_STATS { \
 {name: "unlabeled", TP: 0, FN: 142, FP: 0, TN: 2414, TPR: 0, TNR: 1, PPV: 1, NPV: 0.9444444444444, FNR: 1, FPR: 0, FDR: 1, FOR: 0.0555555555555, F1S: 0, }, \
 {name: "normal", TP: 955, FN: 213, FP: 160, TN: 1228, TPR: 0.8176369863013, TNR: 0.8847262247838, PPV: 0.8565022421524, NPV: 0.8521859819569, FNR: 0.1823630136986, FPR: 0.1152737752161, FDR: 0.1434977578475, FOR: 0.1478140180430, F1S: 0.8366184844502, }, \
 {name: "fall", TP: 1143, FN: 103, FP: 298, TN: 1012, TPR: 0.9173354735152, TNR: 0.7725190839694, PPV: 0.7931991672449, NPV: 0.9076233183856, FNR: 0.0826645264847, FPR: 0.2274809160305, FDR: 0.2068008327550, FOR: 0.0923766816143, F1S: 0.8507629326386, }, \
}

#ifdef IMAI_STATS_ENABLED
static const IMAI_stats IMAI_validation_stats[] = IMAI_VALIDATION_STATS;
#endif

#define IMAI_API_QUEUE

// All symbols in order
#define IMAI_SYMBOL_MAP {"unlabeled", "normal", "fall"}

// Model GUID (16 bytes)
#define IMAI_MODEL_ID {0x48, 0xa2, 0x70, 0xf9, 0x51, 0xae, 0xcd, 0x42, 0x8e, 0x2f, 0xf0, 0x44, 0x43, 0x39, 0x8e, 0x4e}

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

// data_in [2,3] (24 bytes)
#define IMAI_DATA_IN_COUNT (6)
#define IMAI_DATA_IN_TYPE float
#define IMAI_DATA_IN_TYPE_ID IMAGINET_TYPES_FLOAT32
#define IMAI_DATA_IN_SCALE (1)
#define IMAI_DATA_IN_OFFSET (0)
#define IMAI_DATA_IN_IS_QUANTIZED (0)

// data_out [3] (12 bytes)
#define IMAI_DATA_OUT_COUNT (3)
#define IMAI_DATA_OUT_TYPE float
#define IMAI_DATA_OUT_TYPE_ID IMAGINET_TYPES_FLOAT32
#define IMAI_DATA_OUT_SCALE (1)
#define IMAI_DATA_OUT_OFFSET (0)
#define IMAI_DATA_OUT_IS_QUANTIZED (0)

#define IMAI_KEY_MAX (29)



// Return codes
#define IMAI_RET_SUCCESS 0
#define IMAI_RET_NODATA -1
#define IMAI_RET_NOMEM -2

// Exported methods
int FALL_dequeue(float *restrict data_out);
int FALL_enqueue(const float *restrict data_in);
void FALL_init(void);

#endif /* _IMAI_FALL_H_ */
