#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern void Ov002_QueueUpdateEffectNode(int player, int slot, int node, u16 kind, u16 value);
void func_ov002_021d5f1c(int arg0, int arg1) {
    int current = data_ov002_022cf08c.players[arg0 & 1].slots[arg1].chain;
    Ov002Node *node;
    int next;
    int lo, hi;
    int owner;
    if (current == 0) return;
    do {
        node = &data_ov002_022cf08c.nodes[current];
        hi = (node->pair >> 8) & 255;
        next = node->next;
        lo = node->pair & 255;
        if (node->kind == 6 || node->kind == 7 || node->kind == 10) {
            if (data_ov002_022cf08c.players[lo & 1].slots[hi].card.id != 0 && data_ov002_022cf08c.players[lo & 1].slots[hi].active != 0 && !((data_ov002_022cf08c.players[lo & 1].slots[hi].flags >> 6) & 1)) {
                owner = -1;
                switch (Ov002_GetSlotCardId(lo, hi)) {
                case 0x1322: case 0x1466: case 0x169a: case 0x1877: case 0x1a9c:
                    owner = lo;
                    break;
                case 0x13ea:
                    owner = data_ov002_022cf08c.players[lo & 1].slots[hi].counter;
                    break;
                case 0x18bf: case 0x18c0: case 0x18c1: case 0x18c2:
                    if (Ov002_SlotHasAttribute(arg0, arg1, Card_GetAttribute(Ov002_GetSlotCardId(lo, hi))) != 0)
                        owner = node->value & 1;
                    break;
                }
                if (owner >= 0) Ov002_QueueUpdateEffectNode(arg0, arg1, current, 5, (u16)owner);
            }
        }
        current = next;
    } while (next != 0);
}
