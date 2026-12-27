#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonsters(int);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CanSpecialSummon(int);
extern int func_ov002_021ca310(int, int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int func_ov002_0221c8b4(Ov002Effect *effect) {
    int card = 0;
    int count = 0;
    int mode = 2;

    switch (effect->id) {
    case MULTIPLICATION_OF_ANTS:
        card = ARMY_ANT_TOKEN;
        count = 2;
        break;
    case TRICKYS_MAGIC_4:
        card = TRICKY_TOKEN;
        count = Ov002_CountMonsters(1 - effect->player);
        mode = 1;
        break;
    case 0x1810:
        card = 0x1813;
        count = effect->targets[0];
        mode = 1;
        break;
    case PHANTASMAL_MARTYRS:
        card = PHANTASMAL_MARTYR_TOKEN;
        count = 3;
        mode = 0;
        break;
    case DANDYLION:
        card = FLUFFY_TOKEN;
        count = 2;
        mode = 1;
        break;
    case 0x1a62:
        card = 0x189c;
        count = 2;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (func_ov002_021ca310(effect->player, card) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        EFFECTS.targetIndex = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < count) {
            Ov002CardWord rec = {0};
            rec.id = card;
            rec.player = effect->player;
            func_ov002_0227ab74(effect->player, &rec, 1, mode, 1);
            EFFECTS.targetIndex++;
            return 0x7f;
        }
        func_ov002_021e2b6c();
        return 0;
    default:
        return 0;
    }
}
