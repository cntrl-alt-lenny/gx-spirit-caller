#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; } Card;
struct Player { char pad[0x260]; Card cards[128]; char tail[0x408]; };
struct State { char pad[0x494]; int start; u16 entries[128]; char gap[0x114]; u32 count; };
extern char data_ov002_022cf08c[];
extern struct State data_ov002_022ce1a8;
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);
int Ov002_GetDeckFusionMaterialAction(int player, int area, int index)
{
    int value; int id; int i; u32 start; u32 count;
    if (area == DECK) {
        u32 base = (u32)data_ov002_022cf08c + (player & 1) * 0x868;
        Card *card = (Card *)(base + 0x260); card += index; id = card->id;
        value = card->value * 2 + card->bit;
        if (Ov002_IsCardProhibited(id, value) != 0) return 0;
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    count = data_ov002_022ce1a8.count; i = 0; if (i < count) { start = data_ov002_022ce1a8.start; do { if (value == data_ov002_022ce1a8.entries[(start + i) & 0x7f]) return 0; i++; } while (i < count); }
    return 0x800;
}
