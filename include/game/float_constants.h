#ifndef GAME_FLOAT_CONSTANTS_H_
#define GAME_FLOAT_CONSTANTS_H_

typedef union {
    unsigned int bits;
    float value;
} FloatConstant;

typedef union {
    unsigned int words[2];
    double value;
} DoubleConstant;
extern FloatConstant gFloatNanBits;
extern FloatConstant gFloatInfinity;
extern DoubleConstant gDoubleInfinity;

#endif
