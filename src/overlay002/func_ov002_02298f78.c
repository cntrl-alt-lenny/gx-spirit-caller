#include "game/ov002_duel.h"

extern int func_ov002_021c9e14(int arg0);
extern int func_ov002_0226eb48(int a, int b);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountTributesForSummon(int self, int id, int check);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountSlotMatches(int self, int arg2);
extern int func_ov002_02281994(int player, int id);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern int func_ov002_02271a78(int arg0, int arg1, int arg2);
int func_ov002_02298f78(int player) {
    unsigned int i;
    int id, accept;

    Ov002CardWord *card;
    int opponent;
    if (func_ov002_021c9e14(player) == 0) return 0;
    i = 0;
    if (i < data_ov002_022cf16c.players[player & 1].handCount) {
        opponent = 1-player;
        card = data_ov002_022cf16c.players[player & 1].hand;
        do {
            id = card->id;
            if (func_ov002_0226eb48(player, card->index * 2 + card->player) & 0x10) {
                accept = 0;
                switch (id) {
                case 0x1386: case 0x1387: case 0x1388: case 0x16ec:
                case 0x1b2e: case 0x1b2f: accept = 1; break;
                case 0x147b: if (data_ov002_022cf16c.players[player & 1].handCount == 1) accept = 1; break;
                case 0x154b:
                    if (Ov002_CountMonsters(opponent) != 0 && Ov002_CountTributesForSummon(player, id, 1) >= 3) accept = 1;
                    else accept = 0;
                    break;
                case 0x13b5:
                    if (Ov002_CountSpellsAndTraps(opponent) != 0 && Ov002_CountTributesForSummon(player, id, 1) >= 3) accept = 1;
                    else accept = 0;
                    break;
                case 0x1905: accept = Ov002_CountSlotMatches(player, id) == 0; break;
                case 0x19bc:
                    if (Ov002_CountSlotMatches(player, 0x1870) != 0 ||
                        (func_ov002_02281994(player, 0x18f6) != 0 &&
                        (func_ov002_02281994(player, 0x12e5) != 0 || func_ov002_02281994(player, 0x18fe) != 0))) accept = 1;
                    else accept = 0;
                    break;
                case 0x1870:
                    if (Ov002_CountSlotMatches(player, 0x1870) != 0 || Ov002_CountSlotMatches(player, 0x18f6) != 0) accept = 1;
                    else accept = 0;
                    break;
                case 0x185d:
                    if (Ov002_CountTributableMonstersExcept(player, -1) != 0 && Ov002_CountListableCards(player, id, 0) != 0) accept = 1;
                    else accept = 0;
                    break;
                }
                if (accept != 0) {
                    data_ov002_022cf16c.selectionPlayer = player;
                    data_ov002_022cf16c.selectedPlayer = player;
                    {
                        Ov002CardWord *selected = data_ov002_022cf16c.players[player & 1].hand;
                        int key = selected[i].index * 2 + selected[i].player;
                        data_ov002_022cf16c.selectedCopy = key;
                    }
                    func_ov002_02271a78(1, 0, 1);
                    return 1;
                }
            }
            card++;
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].handCount);
    }
    return 0;
}
