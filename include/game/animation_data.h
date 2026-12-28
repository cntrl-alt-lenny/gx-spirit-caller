#ifndef GAME_ANIMATION_DATA_H_
#define GAME_ANIMATION_DATA_H_

typedef struct {
    void *content;         /* the data of the frame */
    unsigned short frames; /* how long it shows */
    unsigned short unk06;
} G2dAnimFrame;            /* 8 bytes */

typedef struct {
    unsigned short frameCount;
    unsigned short loopStartFrame;
    unsigned int type;     /* 0x04: the low byte is the kind of G2dAnimFrame.content */
    int playMode;          /* 0x08 */
    G2dAnimFrame *frames;  /* 0x0c */
} G2dAnimSequence;

/* What AnimationControl.callback of game/scene2d.h holds. */
typedef struct G2dAnimCallback {
    volatile int type; /* 0: none, else a G2D_ANIM_CALLBACK_... value */
    int arg;
    void (*func)(int arg, int value); /* value: the frame's number, or see AT_END */
    unsigned short frame;             /* for G2D_ANIM_CALLBACK_AT_FRAME */
} G2dAnimCallback;

#define G2D_ANIM_CALLBACK_AT_END 1 /* SequenceEdgeHandle_ calls it; value is the time left over */
#define G2D_ANIM_CALLBACK_AT_FRAME 2
#define G2D_ANIM_CALLBACK_EVERY_FRAME 3

/* The kind of content, and so which of the three layouts below it is. */
#define G2D_ELEMENT_INDEX 0
#define G2D_ELEMENT_INDEX_T 2

typedef struct G2dAnimElement {
    unsigned short index; /* of the cell */
    unsigned short rotZ;
    union {
        struct {
            int scaleX, scaleY;
            short x, y;
        } srt;
        struct {
            short x, y;
        } t;
    } u;
} G2dAnimElement;

#endif
