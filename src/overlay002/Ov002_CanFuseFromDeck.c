#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

struct State { char pad[0x494]; u32 start; u16 entries[128]; char gap[0x104]; int key; int unk; u32 max; int unk2; u32 count; int flag; };
extern struct State data_ov002_022ce288;

extern int Card_GetFrame(int id);
extern int func_02030b84(int a0);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_GetFusionMaterialCount(int fusionId);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int cardId, int use);
extern int Ov002_GetDeckFusionMaterialAction(int player, int area, int index);
int Ov002_CanFuseFromDeck(int player, int key)
{
    u32 i;
    if (Card_GetFrame(key) != 3) return 0;
    if (Ov002_IsCardProhibited(key, -1) != 0) return 0;
    if (func_02030b84(key) == 0) return 0;
    data_ov002_022ce288.key = key;
    data_ov002_022ce288.max = Ov002_GetFusionMaterialCount(key);
    data_ov002_022ce288.count = 0;
    data_ov002_022ce288.flag = 1;
    Ov002_LoadFusionRequirements();
    i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].deckCount) {
        do {
            if (Ov002_GetDeckFusionMaterialAction(player, DECK, i)) {
                Ov002_MatchFusionMaterialCard(data_ov002_022cf16c.players[player & 1].deck[i].id, 1);
                data_ov002_022ce288.entries[(data_ov002_022ce288.start + data_ov002_022ce288.count++) & 0x7f] = data_ov002_022cf16c.players[player & 1].deck[i].index * 2 + data_ov002_022cf16c.players[player & 1].deck[i].player;
                if (data_ov002_022ce288.count >= data_ov002_022ce288.max) return 1;
            }
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
    }
    return 0;
}
