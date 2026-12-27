#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
typedef unsigned int u32;
struct S {
    u16 id;
    u16 side:1;
    u16 rest:15;
    u16 pad[2];
    u16 low;
    u16 high;
};
extern char data_ov002_022ce288[];
extern char data_ov002_022d0e6c[];
extern char data_ov002_022cf16c[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FindInHand(u32 a, u32 b);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int arg2);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226b054(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
int Ov002_ResolveAbyssalDesignator(struct S *self) {
    u16 value = (unsigned char)self->low | ((unsigned char)self->high << 8);
    int idx;
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (Ov002_ListCards(1 - self->side, self->id, value) == 0) return 0x78;
        Ov002_RequestCardListChoice(1 - self->side, self->id, value);
        return 0x7f;
    case 0x7f:
        idx = Ov002_FindInHand(1 - self->side, *(u16 *)(data_ov002_022d0e6c + 0xb2));
        if (idx >= 0) {
            Ov002_SendHandCardToGrave(1 - self->side, data_ov002_022cf16c + ((1 - self->side) & 1) * 0x868 + 0x120 + idx * 4, 1);
        } else {
            Ov002_QueueRemoveFromPlayOrSendToGrave(1 - self->side, *(u16 *)(data_ov002_022d0e6c + 0xb2), 1);
        }
        Ov002_QueueDeckShuffle(1 - self->side);
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(1 - self->side, 1);
        return 0x77;
    case 0x77:
        Ov002_ShowPrompt(self->side, MSG_NO_DECK_TARGET);
        return 0x76;
    case 0x76:
        func_ov002_0226b054(self->side);
        return 0x75;
    case 0x75:
        Ov002_QueueSetHandOpen(1 - self->side, 0);
        Ov002_QueueDeckShuffle(1 - self->side);
        return 0;
    default:
        return 0;
    }
}

