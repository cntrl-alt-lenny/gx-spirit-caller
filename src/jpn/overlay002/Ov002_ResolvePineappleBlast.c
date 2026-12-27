#include "../game/ov002_duel.h"

typedef short s16;

typedef struct {
    u16 id;
    u16 b : 1;
    u16 rest : 15;
} Unit;

typedef struct {
    char pad[0x5a8];
    s32 state;
} State;

extern State data_ov002_022ce1a8;

extern s32 Ov002_CountMonsters(s32 a);
extern int Ov002_DestroySlot(Unit *u, s32 a, s32 b);
extern int Ov002_FitsSlotDestroyOpposingMonsters(void *effect, int player, int targetSlot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_RequestChooseEffectTarget(s32 player, s32 effectId, s32 value);

s32 Ov002_ResolvePineappleBlast(Unit *u)
{
    s32 a = Ov002_CountMonsters(1 - u->b);
    if (a <= Ov002_CountMonsters(u->b)) {
        return 0;
    }
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        return 0x7f;
    case 0x7f:
        if (Ov002_CountSlotsWhere(u, Ov002_FitsSlotDestroyOpposingMonsters) == 0) {
            return 0;
        }
        Ov002_RequestChooseEffectTarget(1 - u->b, u->id, 0);
        return 0x7e;
    case 0x7e: {
        s32 v = data_ov002_022cf08c.replyValues[0];
        Ov002_DestroySlot(u, v & 0xff, (v >> 8) & 0xff);
        return 0x7f;
    }
    default:
        return 0;
    }
}
