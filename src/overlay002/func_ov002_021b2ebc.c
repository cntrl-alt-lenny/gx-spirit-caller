#include "game/ov002_duel.h"

extern int func_ov002_021b9ecc(int player, int kind);
extern int func_0202b878(int id);
extern int func_0202e234(int x);

int func_ov002_021b2ebc(int myPlayer, int idx, int target, int flag3, int mask4, int mask5)
{
    int count = 0;

    while (idx != 0) {
        Ov002Node *node = &data_ov002_022cf16c.nodes[idx];
        int player, kind, who, sel;

        idx = node->next;

        if (node->kind < 6 || node->kind > 0xb) {
            continue;
        }

        player = node->pair & 0xff;
        kind = (node->pair >> 8) & 0xff;
        who = func_ov002_021b9ecc(player, kind);
        if (who != target) {
            continue;
        }
        if (data_ov002_022cf16c.leavingSlots & (1 << (kind + player * 16))) {
            continue;
        }
        if (flag3) {
            Ov002Slot *row = &data_ov002_022cf16c.players[player & 1].slots[kind];
            if ((row->flags >> 6) & 1) {
                continue;
            }
        }

        sel = (myPlayer != player) + 1;

        if ((mask4 & sel) > 0) {
            int r = func_0202b878(who);
            if (r == 0x16) {
                continue;
            }
            if (kind >= 5 && kind <= 0xa) {
                if (func_0202e234(who) != 0) {
                    continue;
                }
            }
        }
        if ((mask5 & sel) > 0) {
            int r = func_0202b878(who);
            if (r == 0x17) {
                continue;
            }
        }
        count++;
    }
    return count;
}
