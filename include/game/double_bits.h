#ifndef GAME_DOUBLE_BITS_H_
#define GAME_DOUBLE_BITS_H_

typedef union {
    double value;
    unsigned long long bits;
    struct { unsigned int lo, hi; } words;
} DoubleBits;

#endif /* GAME_DOUBLE_BITS_H_ */
