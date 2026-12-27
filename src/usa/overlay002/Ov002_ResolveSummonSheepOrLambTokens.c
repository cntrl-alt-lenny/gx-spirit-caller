#include "../game/ov002_effect_steps.h"

extern int data_ov002_022be02c[];
extern int data_ov002_022be034[];
extern char data_ov002_022cf1a8[];
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_CanSpecialSummonExceptSource(int, int);
extern int func_ov002_021ca310(int, int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);

int Ov002_ResolveSummonSheepOrLambTokens(Ov002Effect *effect) {
    int count = 0;
    int *cards = 0;

    if (effect->id != SCAPEGOAT) {
        if (effect->id == STRAY_LAMBS) {
            cards = data_ov002_022be02c;
            count = 2;
        }
    } else {
        cards = data_ov002_022be034;
        count = 4;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CountFreeMonsterZones(effect->player) < count) {
            return 0;
        }
        if (Ov002_CanSpecialSummonExceptSource(effect->player, effect->id) == 0) {
            return 0;
        }
        if (func_ov002_021ca310(effect->player, cards[0]) == 0) {
            return 0;
        }
        if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
            if ((*(u32 *)(data_ov002_022cf1a8 + (effect->player & 1) * (int)sizeof(Ov002Player)) >>
                    16) & 1) {
                return 0;
            }
        }
        func_ov002_021e2a4c();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex >= count) {
            return 0x7e;
        }
        {
            Ov002CardWord record = {0};
            record.id = cards[EFFECTS.targetIndex];
            record.player = effect->player;
            func_ov002_0227ab74(effect->player, &record, 1, 1, 1);
        }
        EFFECTS.targetIndex++;
        return 0x7f;
    case 0x7e:
        func_ov002_021e2b6c();
    }
    return 0;
}
