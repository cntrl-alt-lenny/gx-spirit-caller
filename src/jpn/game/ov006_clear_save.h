#ifndef GAME_OV006_CLEAR_SAVE_H_
#define GAME_OV006_CLEAR_SAVE_H_

/* What the next frame has to do. */
typedef struct {
    int kind;                       /* REQUEST_... */
    int dialog;                     /* DIALOG_... */
} Request;
enum { REQUEST_NONE, REQUEST_SAVE, REQUEST_DIALOG };

typedef struct {
    int step;
    int unk4;                       /* 0 at the start of each step */
    int uses3d;                     /* the 3D engine has the upper screen */
    Request request;                /* 0x0c */
    int saved;                      /* 0x14: without an error */
} ClearSave;                        /* 0x18 bytes */
extern ClearSave gOv006_ClearSave;

#endif
