#include "ov004_aoss.h"

/* The key of the messages: 2 bytes from the message, then the shared part. One file, as the
 * second symbol does not start at a multiple of 4. */
u8 gOv004_AossCipherKey[2];
u8 gOv004_AossCipherSharedKey[98];
