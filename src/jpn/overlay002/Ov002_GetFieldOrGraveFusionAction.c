#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern struct { char pad0[0x48c]; u16 *cur; int unknown490; unsigned int start; u16 q[0x80]; char pad1[0x114]; unsigned int count; } data_ov002_022ce1a8;
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_MatchFusionMaterialSlot(int player, int slot, int use);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int func_ov002_021c2250(int self, int arg1, int unused2);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);
extern int Ov002_FindFreeMonsterZone(int a);
extern int Ov002_IsZoneUsable(int side, int slot);
int Ov002_GetFieldOrGraveFusionAction(int player, int area, int index) {
    int r4;
    int n;
    Ov002CardWord *w;
    int id; int i; unsigned int start; unsigned int cnt;
    n = area + index;
    if (n <= 4) {
        if (Ov002_GetSlotCardId(player, n) == 0) return 0;
        w = &data_ov002_022cf08c.players[player & 1].slots[n].card;
        r4 = w->index * 2 + w->player;
        if (Ov002_IsSlotProhibited(player, n) != 0) return 0;
        if (Ov002_MatchFusionMaterialSlot(player, n, 0) == 0) return 0;
        if (Ov002_IsUnaffectedBySpell(player, n, 0) != 0) return 0;
        if (func_ov002_021c2250(player, n, *data_ov002_022ce1a8.cur) == 0) return 0;
    } else if (area == GRAVE) {
        w = &data_ov002_022cf08c.players[player & 1].grave[index];
        id = w->id;
        r4 = w->index * 2 + w->player;
        if (Ov002_IsCardProhibited(id, r4) != 0) return 0;
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    cnt = data_ov002_022ce1a8.count;
    i = 0;
    if (i < cnt) {
        start = data_ov002_022ce1a8.start;
        do {
            if (r4 == data_ov002_022ce1a8.q[(start + i) & 0x7f]) return 0;
            i++;
        } while (i < cnt);
    }
    if (Ov002_FindFreeMonsterZone(player) < 0 && data_ov002_022ce1a8.count == 0) {
        if (n > 4) return 0;
        if (Ov002_IsZoneUsable(player, n) == 0) return 0;
    }
    return 0x800;
}
