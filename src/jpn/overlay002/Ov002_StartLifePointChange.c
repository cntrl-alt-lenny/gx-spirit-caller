#include "../game/ov002_status.h"
#include "../game/scene2d.h"

extern char gOv002_LifeChangeMode0Path[];
extern char gOv002_LifePointLossDigitsPath[];
extern void Task_Invoke(void *block);

/* Starts the life point display of a side: loads the digits (mode 0 has its own) and plays the
 * sound of the mode. LIFE_BATTLE has no sound, LIFE_SET_TOTAL neither digits nor sound. */
void Ov002_StartLifePointChange(Ov002StatusPanel *self, signed long side, int delta, int mode) {
    GraphicsLoadRequest load;

    if (delta == 0) {
        return;
    }
    self->change[side] = delta;
    self->changeMode = mode;
    self->changeTimer = 0x100;
    if (mode != LIFE_BATTLE) {
        self->remaining[side] = delta;
    }
    if (mode != LIFE_SET_TOTAL) {
        void *file;
        char *path;
        if (mode == 0) {
            path = gOv002_LifeChangeMode0Path;
        } else {
            path = gOv002_LifePointLossDigitsPath;
        }
        file = File_Load(path, 4, 0);
        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = LAYER_OBJ;
        load.tileOffset = 0x4780;
        load.paletteOffset = 0;
        GraphicsLoad_Run(&load);
        Task_Invoke(file);
    }
    /* The slot -1 is worked out from the sound number to match. */
    switch (self->changeMode) {
    case 1:
    case 2: {
        int sound = 0x39;
        int slot = sound - 0x3a;
        Sound_PlayEffect(sound, slot, 0, 1);
        return;
    }
    case 3: {
        int sound = 0x4b;
        int slot = sound - 0x4c;
        Sound_PlayEffect(sound, slot, 0, 1);
        return;
    }
    case 0: {
        int sound = 0x40;
        int slot = sound - 0x41;
        Sound_PlayEffect(sound, slot, 0, 1);
        break;
    }
    default:
        break;
    }
}
