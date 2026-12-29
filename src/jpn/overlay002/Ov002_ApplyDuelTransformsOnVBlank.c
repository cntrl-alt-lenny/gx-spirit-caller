#include "../game/ov002_screen.h"

typedef struct {
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
} PendingTransform;

typedef struct {
    unsigned char pad[0x88];
    PendingTransform mainBg2;
    PendingTransform mainBg3;
    PendingTransform subBg2;
    PendingTransform subBg3;
} DuelTransforms;

typedef struct {
    volatile unsigned int w0;
    volatile unsigned int w1;
    volatile unsigned int w2;
    volatile unsigned int w3;
} TransformRegisters;

extern DuelTransforms gOv002_DuelScene;

void Ov002_ApplyDuelTransformsOnVBlank(void) {
    if (gOv002_DuelScene.mainBg2.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04000020;
        mmio->w0 = gOv002_DuelScene.mainBg2.w0;
        mmio->w1 = gOv002_DuelScene.mainBg2.w1;
        mmio->w2 = gOv002_DuelScene.mainBg2.w2;
        mmio->w3 = gOv002_DuelScene.mainBg2.w3;
        gOv002_DuelScene.mainBg2.w0 = 0;
    }
    if (gOv002_DuelScene.mainBg3.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04000030;
        mmio->w0 = gOv002_DuelScene.mainBg3.w0;
        mmio->w1 = gOv002_DuelScene.mainBg3.w1;
        mmio->w2 = gOv002_DuelScene.mainBg3.w2;
        mmio->w3 = gOv002_DuelScene.mainBg3.w3;
        gOv002_DuelScene.mainBg3.w0 = 0;
    }
    if (gOv002_DuelScene.subBg2.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04001020;
        mmio->w0 = gOv002_DuelScene.subBg2.w0;
        mmio->w1 = gOv002_DuelScene.subBg2.w1;
        mmio->w2 = gOv002_DuelScene.subBg2.w2;
        mmio->w3 = gOv002_DuelScene.subBg2.w3;
        gOv002_DuelScene.subBg2.w0 = 0;
    }
    if (gOv002_DuelScene.subBg3.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04001030;
        mmio->w0 = gOv002_DuelScene.subBg3.w0;
        mmio->w1 = gOv002_DuelScene.subBg3.w1;
        mmio->w2 = gOv002_DuelScene.subBg3.w2;
        mmio->w3 = gOv002_DuelScene.subBg3.w3;
        gOv002_DuelScene.subBg3.w0 = 0;
    }
}
