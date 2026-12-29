#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_areas.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; } Card;
struct Player { char pad[0x260]; Card cards[128]; char tail[0x408]; };
int Ov002_GetDeckFusionMaterialAction(int player, int area, int index)
{
    int value; int id; int i; u32 start; u32 count;
    if (area == DECK) {
        u32 base = (u32)&gOv002_Duel + (player & 1) * 0x868;
        Card *card = (Card *)(base + 0x260); card += index; id = card->id;
        value = card->value * 2 + card->bit;
        if (Ov002_IsCardProhibited(id, value) != 0) return 0;
        if (Ov002_MatchFusionMaterialCard(id, 0) == 0) return 0;
    } else {
        return 0;
    }
    count = gOv002_Chain.index;
    i = 0;
    if (i < count) {
        start = gOv002_Chain.start;
        do {
            if (value == gOv002_Chain.extraTargets[(start + i) & 0x7f]) {
                return 0;
            }
            i++;
        } while (i < count);
    }
    return 0x800;
}
