#ifndef GAME_WIDE_PRINT_BUFFER_H
#define GAME_WIDE_PRINT_BUFFER_H

typedef struct WidePrintBuffer {
    unsigned short *data;
    unsigned int size;
    unsigned int pos;
} WidePrintBuffer;

#endif
