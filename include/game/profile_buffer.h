#ifndef GAME_PROFILE_BUFFER_H_
#define GAME_PROFILE_BUFFER_H_

/* Bytes to send or receive. The buffer has room for a final zero beyond capacity. */
typedef struct GpBuffer {
    char *buffer;
    int capacity;
    int len;
    int pos;                            /* bytes of it already sent or handled */
} GpBuffer;                             /* 0x10 bytes */

#endif /* GAME_PROFILE_BUFFER_H_ */
