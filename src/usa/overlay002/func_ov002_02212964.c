#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 mid : 15;
    u16 p0 : 2;
    u16 b2 : 1;
    u16 rest : 13;
};

struct Ent {
    u32 lo : 13;
    u32 rest : 19;
};

extern s32 gOv002_Chain[];

extern void Ov002_ShowPrompt(s32 player, s32 text);
extern void Ov002_OpenCardList(s32 player, s32 mode, s32 card, s32 filter);
extern struct Ent *Ov002_GetChosenListCard(void);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(s32 player, s32 id, s32 all, s32 flag);

s32 Ov002_ResolveExtraDeckChoiceToGraveOrRemove(struct Hdr *arg)
{
    if (arg->b2) {
        return 0;
    }
    switch (gOv002_Chain[0x5a8 / 4]) {
    case 0x80:
        if (gOv002_Duel.players[arg->b0 & 1].extraCount == 0) {
            return 0;
        }
        Ov002_ShowPrompt(arg->b0, 0x1b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(arg->b0, LIST_CHOOSE_ONE, arg->w0, 0);
        return 0x7e;
    case 0x7e: {
        s32 lo = Ov002_GetChosenListCard()->lo;
        s32 z = 0;
        Ov002_SendDeckCardsToGraveOrRemoveById(arg->b0, lo, z, z);
        return 0;
    }
    }
    return 0;
}
