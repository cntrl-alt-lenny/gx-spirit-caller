#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct F021f4a4c_Self {
    unsigned short pad0;
    struct { unsigned short bit0:1; unsigned short rest:15; } f2;
    int pad4;
    unsigned short masks[2];
    unsigned short count;
};
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *effect, int unused1);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int command, int args, int c, int d);
int Ov002_StartChooseTributesAndMarkUse(struct F021f4a4c_Self *self, int arg) {
    int side, first, second;
    Ov002Player *player;
    Ov002CardWord *card;
    switch (data_ov002_022ce1a8.step) {
    case 0:
        self->masks[1]=0;
        self->masks[0]=0;
        self->count=0;
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        Ov002_ShowPrompt(self->f2.bit0, MSG_CHOOSE_TRIBUTE);
        data_ov002_022cf08c.dialogResult=1;
        data_ov002_022ce1a8.step++;
        return 0;
    case 2: case 5:
        if (data_ov002_022cf08c.dialogResult == 0) {
            data_ov002_022ce1a8.step=7;
            return 0;
        }
        Ov002_StartSlotSelection(self->f2.bit0,1,(int)Ov002_EffectFitsUnmarkedSlot);
        data_ov002_022ce1a8.step++;
        return 0;
    case 3: case 6:
        if (Ov002_IsTargetPicked()) {
            side=data_ov002_022cf08c.selectedPlayer;
            first=data_ov002_022cf08c.selectedArea;
            second=data_ov002_022cf08c.selectedIndex;
            player=&data_ov002_022cf08c.players[side & 1];
            self->masks[side] |= 1 << (first+second);
            card=&player->slots[first+second].card;
            Ov002_StartScreenCommand(0x28,side,first+second,card->index*2+card->player);
            self->count++;
            data_ov002_022ce1a8.step++;
            return 0;
        } else {
            data_ov002_022ce1a8.step-=2;
            return 0;
        }
    case 4:
        if (self->count >= Ov002_CountFittingSlots(self)) {
            data_ov002_022ce1a8.step=7;
            return 0;
        }
        if (data_ov002_022cd664[self->f2.bit0] == 1) {
            data_ov002_022cf08c.dialogResult=0;
        } else {
            Ov002_AskYesNo(0x138);
        }
        data_ov002_022ce1a8.step++;
        return 0;
    case 7:
        Ov002_TributeOwnSlots(self->f2.bit0,self->masks[0] | self->masks[1]<<16);
        Ov002_StartMarkOncePerTurn(self,arg);
        return 1;
    }
    return 0;
}
