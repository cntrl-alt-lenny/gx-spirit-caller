#ifndef GAME_MB_IMAGE_REGION_H_
#define GAME_MB_IMAGE_REGION_H_

typedef struct ImageRegion {
    unsigned int start;   /* position in the file */
    unsigned char *source, *dest; /* indexed by file position */
    unsigned int size;
} ImageRegion;

#endif
