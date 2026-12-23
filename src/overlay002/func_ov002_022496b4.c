#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_022496b4(int player) {
    unsigned int i = 0;
    Ov002CardWord *p;
    if (data_ov002_022cf16c.players[player & 1].deckCount > i) {
        p = data_ov002_022cf16c.players[player & 1].deck;
        do {
            if (func_0202e234(p->id) == 0) {
                switch (p->id) {
                case 0x1497:
                case 0x1498:
                case 0x1499:
                case 0x149a:
                case 0x17ad:
                case 0x17ae:
                    break;
                default:
                    func_ov002_02253458(player, 13, i);
                    break;
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
    }
}
