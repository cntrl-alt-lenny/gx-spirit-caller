#ifndef GAME_IMAGE_RANGES_H_
#define GAME_IMAGE_RANGES_H_

typedef struct {
    unsigned int start;
    volatile unsigned int size; /* Zero ends the list. */
} ImageRange;
extern const ImageRange *gMbRunningImageRange;
extern const ImageRange gMbRunningImageRanges[3];

#endif
