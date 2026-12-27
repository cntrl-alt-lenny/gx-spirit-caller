#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Node0223def4 {
    u16 f0;
    u16 player:1; u16 slot:5; u16 rest2:10;
    u16 rest4:6; u16 value:9; u16 top4:1;
    u16 rest6:8; u16 count:8;
    u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int phase; int count; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CanRemoveFromGrave(int arg0,int arg1);
extern int Ov002_FindCard(int copy);
extern void *Ov002_GetCardWord(int player,int area,int index);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int player,void *card,int opposing);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_GetTargetCopy(struct Node0223def4 *effect,int index);
int Ov002_ResolveWhiteHornsD(struct Node0223def4 *self) {
    switch(data_ov002_022ce1a8.phase) {
    case 128:
        if (!Ov002_CanRemoveFromGrave(self->player,1-self->player)) return 0;
        data_ov002_022ce1a8.count=0;
        if (self->count) {
            int i;
            func_ov002_021e2a4c();
            for (i=self->count-1;i>=0;i--) {
                u32 packed=Ov002_FindCard(Ov002_GetTargetCopy(self,i));
                int kind=(unsigned char)((u16)packed >> 8);
                if (kind==GRAVE) {
                    Ov002CardWord *key=Ov002_GetCardWord((unsigned char)packed,kind,(u16)(packed>>16));
                    Ov002_QueueRemoveFromPlayByGraveCopy(key->player,key,self->player != key->player);
                    data_ov002_022ce1a8.count++;
                }
            }
            func_ov002_021e2b6c();
        }
        return 127;
    case 127:
        {
            int player=self->player;
            int slot=self->slot;
            Ov002CardWord *key = &data_ov002_022cf08c.players[player&1].slots[slot].card;
            if (self->value != key->index*2+key->player) return 0;
            if (data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
            Ov002_QueueAddSlotEffect(player,slot,self->f0,3,(u16)(data_ov002_022ce1a8.count*300));
            return 0;
        }
    }
    return 0;
}
