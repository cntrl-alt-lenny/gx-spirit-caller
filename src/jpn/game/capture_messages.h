#ifndef GAME_CAPTURE_MESSAGES_H_
#define GAME_CAPTURE_MESSAGES_H_

#include "../game/library_objects.h"

typedef struct {
    SndCapture *owner;
    int size;
    int offset;
    char *left;
    char *right;
} CaptureMessage;

extern CaptureMessage gSndCaptureMessages[8];

#endif
