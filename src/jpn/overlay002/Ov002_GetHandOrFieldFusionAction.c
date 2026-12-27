#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x494]; u32 start; u16 entries[128]; char gap[0x114]; u32 count; };

extern struct State data_ov002_022ce1a8;
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsZoneUsable(int side, int slot);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsSlotProhibited(int, int);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);
extern int Ov002_MatchFusionMaterialSlot(int player, int slot, int use);
int Ov002_GetHandOrFieldFusionAction(int player, int area, int index)
{
    int key;
    int pos = area + index;
    int id;
    int i;
    u32 start;
    u32 count;
    Ov002CardWord *p;
    if (pos <= 4) {
        if (Ov002_GetSlotCardId(player, pos) == 0) return 0;
        p = &data_ov002_022cf08c.players[player & 1].slots[0].card;
        p = (Ov002CardWord *)((char *)p + pos * 0x14);
        key = p->index * 2 + p->player;
        if (Ov002_IsSlotProhibited(player, pos) != 0) return 0;
        if (Ov002_MatchFusionMaterialSlot(player, pos, 0) == 0) return 0;
        if (Ov002_IsUnaffectedBySpell(player, pos, 0) != 0) return 0;
    } else if (area == HAND) {
        p = data_ov002_022cf08c.players[player & 1].hand;
        p += index;
        id = p->id;
        key = p->index * 2 + p->player;
        if (Ov002_IsCardProhibited(id, key) != 0) return 0;
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    count = data_ov002_022ce1a8.count;
    i = 0;
    if (i < count) {
        start = data_ov002_022ce1a8.start;
        do {
        if (key == data_ov002_022ce1a8.entries[(start + i) & 0x7f]) return 0;
            i++;
        } while (i < count);
    }
    if (Ov002_FindFreeMonsterZone(player) < 0 && data_ov002_022ce1a8.count == 0) {
        if (pos > 4) return 0;
        if (Ov002_IsZoneUsable(player, pos) == 0) return 0;
    }
    return 0x800;
}
