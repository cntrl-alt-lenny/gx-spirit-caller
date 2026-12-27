#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 value; u16 player:1; u16 rest:15; } Arg;
typedef struct { u32 pad:13; u32 flag:1; u32 rest:18; } Slot;
extern u32 data_ov002_022ce288[];
extern char data_ov002_022cf178[];
extern u16 data_ov002_022d0e6c[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountMonstersInHand(int idx);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, int flag);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
int Ov002_ResolveTrapDustshoot(Arg *p) {
    switch (*(int *)((char *)data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (*(int *)(data_ov002_022cf178 + ((1 - p->player) & 1) * 0x868) == 0) return 0;
        if (Ov002_CountMonstersInHand(1 - p->player) == 0) return 0x64;
        Ov002_RequestChooseOtherHandCard(p->player, p->value, 1);
        return 0x7f;
    case 0x7f: {
        int n = *(u16 *)((char *)data_ov002_022d0e6c + 0xb0);
        u32 flag = ((Slot *)Ov002_GetCardWord(1 - p->player, HAND, n))->flag;
        Ov002_QueueMoveCopyHandToDeck(1 - p->player, n, 1);
        Ov002_QueueDeckShuffle(flag);
        return 0;
    }
    case 0x64:
        Ov002_QueueSetHandOpen(1 - p->player, 1);
        return 0x63;
    case 0x63:
        Ov002_ShowPrompt(p->player, MSG_NO_HAND_TARGET);
        return 0x62;
    case 0x62:
        Ov002_QueueSetHandOpen(1 - p->player, 0);
        return 0;
    }
    return 0;
}
