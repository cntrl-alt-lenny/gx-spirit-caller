/* Display sort. */
#ifndef GAME_DISPLAY_SORT_H_
#define GAME_DISPLAY_SORT_H_

#include "gx_dma.h"

/* depth buffer with W */
extern int gDepthBufferW;
/* Manual sorting of transparent polygons. The password and credits scenes send this
 * and the depth buffer setting as the two bits of SWAP_BUFFERS. */
extern int gManualSort;

#endif
