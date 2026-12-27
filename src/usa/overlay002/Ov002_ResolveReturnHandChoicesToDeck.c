#include "../game/ov002_duel.h"

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 mid : 15;
    u16 p0 : 2;
    u16 b2 : 1;
    u16 rest : 13;
};

extern s32 data_ov002_022cd664[];
extern s32 data_ov002_022ce1a8[];

extern int Ov002_AskYesNo(s32 text);
extern void Ov002_QueueMoveCopyHandToDeck(s32 player, s32 index, s32 flag);
extern int Ov002_GetOwnHandAction(int arg0, int arg1);
extern void func_ov002_02259204(void *filter);
extern s32 Ov002_IsTargetPicked(void);

s32 Ov002_ResolveReturnHandChoicesToDeck(struct Hdr *arg)
{
    if (arg->b2) {
        return 0;
    }
    if (data_ov002_022cd664[arg->b0] == 1) {
        return 0;
    }
    switch (data_ov002_022ce1a8[0x5a8 / 4]) {
    case 0x80:
        if (data_ov002_022cf08c.players[arg->b0 & 1].handCount == 0) {
            return 0;
        }
        Ov002_AskYesNo(0x1e);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.dialogResult == 0) {
            return 0;
        }
        func_ov002_02259204(Ov002_GetOwnHandAction);
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_QueueMoveCopyHandToDeck(arg->b0, data_ov002_022cf08c.selectedIndex, 0);
        }
        return 0x80;
    }
    return 0;
}
