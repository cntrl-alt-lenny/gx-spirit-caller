#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
extern struct Phase data_ov002_022cd318;

extern int data_ov002_022cd744[];

extern int func_ov002_0226eb5c(int a, int b, int c, int d);
extern int func_ov002_021ae4bc(int self, int idx);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern int func_ov002_02271ab4(void);
int func_ov002_02272414(void) {
    int mask;
    switch (data_ov002_022cd300.phase) {
    case 0:
        mask = data_ov002_022cd300.mode ? 0x40 : 0x10;
        if ((mask & func_ov002_0226eb5c(data_ov002_022cd300.player, data_ov002_022cd300.index, 2, data_ov002_022cd300.option)) > 0) {
            if ((mask & func_ov002_0226eb5c(data_ov002_022cd300.player, data_ov002_022cd300.index, 0, data_ov002_022cd300.option)) > 0) {
                if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                    data_ov002_022cf16c.dialogResult = 1;
                else
                    func_ov002_021ae4bc(0x72, data_ov002_022cd300.index);
            } else {
                data_ov002_022cf16c.dialogResult = 1;
            }
        } else {
            data_ov002_022cf16c.dialogResult = 0;
        }
        data_ov002_022cd318.phase++;
        return 0;
    case 1:
        if (data_ov002_022cf16c.dialogResult) {
            int selected = 0;
            int i;
            data_ov002_022cd300.count = 0;
            data_ov002_022cd300.savedCard = 0x197f;
            for (i = data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].graveCount - 1; i >= 0; i--) {
                if (data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].grave[i].id == 0x197f) {
                    if (!Ov002_SlotHasEffectValue(data_ov002_022cd300.player, 11, 0x197f, data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].grave[i].index * 2 + data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].grave[i].player)) {
                        selected = data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].grave[i].index * 2 + data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].grave[i].player;
                        break;
                    }
                }
            }
            Ov002_QueueCardActivation(data_ov002_022cd300.player, 14, selected);
            Ov002_AddPlayerEffect(data_ov002_022cd300.player, 0x197f, 5, (unsigned short)selected);
            return 1;
        }
        data_ov002_022cd300.phase = 0;
        break;
    }
    return func_ov002_02271ab4();
}
