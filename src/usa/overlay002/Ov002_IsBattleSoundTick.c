#include "../game/ov002_animation.h"

int Ov002_IsBattleSoundTick(Ov002Animation *effects, int side, int frame) {
    short *ticks = 0;
    int i = 0;
    Ov002AttackAnimation *row = gOv002_AttackAnimations;
    int effectId = effects->effect[side];

    do {
        if (row->effectId == effectId) {
            ticks = row->ticks[effects->strength[side]];
            break;
        }
        i++;
        row++;
    } while (i < BATTLE_SOUND_ROWS);
    if (ticks == 0) {
        return 0;
    }
    for (i = 0;; i++) {
        int tick = ticks[i];
        if (tick < 0) {
            return 0;
        }
        if (frame == tick) {
            return 1;
        }
    }
}
