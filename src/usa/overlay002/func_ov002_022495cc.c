#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_022495cc(int player) {
    unsigned int i = 0;
    Ov002CardWord *p;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        p = data_ov002_022cf08c.players[player & 1].deck;
        do {
            if (func_0202e1e0(p->id) == 0) {
                switch (p->id) {
                case 0x1497:
                case 0x1498:
                case 0x1499:
                case 0x149a:
                case 0x17ad:
                case 0x17ae:
                    break;
                default:
                    func_ov002_02253370(player, 13, i);
                    break;
                }
            }
            i++;
            p++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
