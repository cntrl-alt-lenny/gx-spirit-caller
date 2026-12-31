#ifndef GAME_OBJECT_SIZE_H_
#define GAME_OBJECT_SIZE_H_

/* The largest hardware object that fits an area, as an index into gObjMaxSizeShifts. */

/* Exception allowed by the owner: this compiler never makes the clz instruction from C, and the
 * original has it in the middle of compiled code. */
static inline unsigned int CountLeadingZeros(unsigned int x) {
    asm { clz x, x }
    return x;
}

/* The logarithm of a length of 1 to 7 characters; 3 (8 characters) for all longer ones. */
static inline int GetObjSizeIndex(int length) {
    return length >= 8 ? 3 : 31 - (int)CountLeadingZeros(length);
}

#endif /* GAME_OBJECT_SIZE_H_ */
