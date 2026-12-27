#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Arg { u16 value; u16 side:1; u16 pad:13; u16 flip:1; u16 last:1; };
extern u32 Ov002_MoveSlotsByEffect(struct Arg *arg, u32 mask, int kind, int flags);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_RemoveSlotAndKeepEffects(struct Arg *arg, int side, int index, int flags)
{
    u32 mask = 1 << (index + (side << 4));
    if (mask & Ov002_MoveSlotsByEffect(arg, mask, REMOVED, flags)) {
        u16 next = data_ov002_022cf08c.players[side & 1].slots[index].chain;
        while (next != 0) {
            Ov002Node *entry = &data_ov002_022cf08c.nodes[next];
            u32 type = entry->kind;
            next = entry->next;
            if (type < 6) {
                switch (entry->pair) {
                case 0x17d2: case 0x17d5: case 0x1814: case 0x1822:
                case 0x185e: case 0x18af: case 0x1a1f: case 0x1a20:
                case 0x1a21: case 0x1ad7: case 0x1ad8:
                    {
                        Ov002Slot *slot = &data_ov002_022cf08c.players[side & 1].slots[index];
                        Ov002_AddPlayerEffect(side, entry->pair, (u16)((type & 15) | ((unsigned char)(entry->unk2 & 15) << 4)), (u16)(slot->card.index * 2 + slot->card.player));
                    }
                    break;
                }
            }
        }
        return 1;
    }
    return 0;
}
