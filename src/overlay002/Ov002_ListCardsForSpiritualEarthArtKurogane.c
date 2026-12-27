#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int data_ov002_022cf180[];
extern int Card_IsMonster(int id);
extern int Card_GetLevel(int id);
extern int Ov002_CardHasAttribute(int id, int k);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);

struct Entry0224fd94 {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned mid : 8;
    unsigned hi : 8;
    unsigned rest : 2;
};

void Ov002_ListCardsForSpiritualEarthArtKurogane(int player, int unused, int other) {
    unsigned int idx = 0;
    int id;
    struct Entry0224fd94 *row;
    char *base;
    if (*(unsigned int *)((char *)data_ov002_022cf180 + (player & 1) * 0x868) > idx) {
        row = (struct Entry0224fd94 *)((char *)data_ov002_022cf16c + (player & 1) * 0x868 + 0x418);
        base = (char *)data_ov002_022cf16c + (player & 1) * 0x868;
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 && Card_GetLevel(id) <= 4 && Ov002_CardHasAttribute(id, 5) != 0
                && other != row->hi * 2 + row->lo && func_ov002_021c33e4(player, player, idx) != 0) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}
