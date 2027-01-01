#include "game/hw_registers.h"
#include "game/ov002_view.h"
#include "game/ov002_screen.h"

void Ov002_ApplyDuelTransformsOnVBlank(void) {
    if (gOv002_DuelScene.mainBg2.w0 != 0) {
        volatile Ov002Transform *mmio = (volatile Ov002Transform *)REG_ADDR_BG2PA;
        mmio->w0 = gOv002_DuelScene.mainBg2.w0;
        mmio->w1 = gOv002_DuelScene.mainBg2.w1;
        mmio->w2 = gOv002_DuelScene.mainBg2.w2;
        mmio->w3 = gOv002_DuelScene.mainBg2.w3;
        gOv002_DuelScene.mainBg2.w0 = 0;
    }
    if (gOv002_DuelScene.mainBg3.w0 != 0) {
        volatile Ov002Transform *mmio = (volatile Ov002Transform *)REG_ADDR_BG3PA;
        mmio->w0 = gOv002_DuelScene.mainBg3.w0;
        mmio->w1 = gOv002_DuelScene.mainBg3.w1;
        mmio->w2 = gOv002_DuelScene.mainBg3.w2;
        mmio->w3 = gOv002_DuelScene.mainBg3.w3;
        gOv002_DuelScene.mainBg3.w0 = 0;
    }
    if (gOv002_DuelScene.subBg2.w0 != 0) {
        volatile Ov002Transform *mmio = (volatile Ov002Transform *)REG_ADDR_DB_BG2PA;
        mmio->w0 = gOv002_DuelScene.subBg2.w0;
        mmio->w1 = gOv002_DuelScene.subBg2.w1;
        mmio->w2 = gOv002_DuelScene.subBg2.w2;
        mmio->w3 = gOv002_DuelScene.subBg2.w3;
        gOv002_DuelScene.subBg2.w0 = 0;
    }
    if (gOv002_DuelScene.subBg3.w0 != 0) {
        volatile Ov002Transform *mmio = (volatile Ov002Transform *)REG_ADDR_DB_BG3PA;
        mmio->w0 = gOv002_DuelScene.subBg3.w0;
        mmio->w1 = gOv002_DuelScene.subBg3.w1;
        mmio->w2 = gOv002_DuelScene.subBg3.w2;
        mmio->w3 = gOv002_DuelScene.subBg3.w3;
        gOv002_DuelScene.subBg3.w0 = 0;
    }
}
