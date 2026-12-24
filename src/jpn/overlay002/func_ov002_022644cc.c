#include "../game/ov002_duel.h"

extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_SlotHasEffectValue(int, int, int, int);
extern void Ov002_QueueShowCardEffect(int, int);
extern void Ov002_DiscardHandCard(int side, int, int);
extern int Ov002_SendSlotToGraveByCardId(int, int, int, unsigned short);
extern void Ov002_QueueRemoveSlotEffect(int, int, int, int);
int func_ov002_022644cc(int arg) {
    int i, j, side;
    for (i=0; i<2; i++) {
        side = arg ^ i;
        if (Ov002_SlotHasEffect(side, 11, 0x1379)) {
            for (j=data_ov002_022cf08c.players[side & 1].handCount-1; j>=0; j--) {
                Ov002CardWord *c = &data_ov002_022cf08c.players[side & 1].hand[j];
                if (Ov002_SlotHasEffectValue(side, 11, 0x1379, c->index*2+c->player)) {
                    Ov002_QueueShowCardEffect(side, 0x1379);
                    Ov002_DiscardHandCard(side, j, 0);
                }
            }
            {
            for(j=5;j<=10;j++) {

                if(data_ov002_022cf08c.players[side & 1].slots[j].card.id && data_ov002_022cf08c.players[side & 1].slots[j].active==0) {
                    if(Ov002_SlotHasEffectValue(side,11,0x1379,data_ov002_022cf08c.players[side & 1].slots[j].card.index*2+data_ov002_022cf08c.players[side & 1].slots[j].card.player)) {
                        Ov002_QueueShowCardEffect(side,0x1379);
                        Ov002_SendSlotToGraveByCardId(side,j,0,0x1379);
                    }
                }
            }
            }
            Ov002_QueueRemoveSlotEffect(side,11,0x1379,1);
            return 0;
        }
    }
    return 1;
}
