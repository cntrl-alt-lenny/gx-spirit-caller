#include "game/ov002_areas.h"

typedef unsigned short u16;

struct S02241fec {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];
extern int data_ov002_022d008c[];

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_FindCard(unsigned int copy);
extern void Ov002_AppendEffectChoice(void *self, unsigned short val);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_AskYesNoAboutCard(int question, int copy);

int Ov002_ChooseLinkedCopyFromEffect(struct S02241fec *self) {
    int idx;
    switch (data_ov002_022ce1a8[0x16e]) {
    case 0:
        idx = Ov002_GetSlotEffectValue(self->bit0, PLAYER_EFFECTS, 0x1415);
        if (idx >= 0) {
            Ov002_FindCard(idx);
            Ov002_AppendEffectChoice(self, (unsigned short)idx);
            Ov002_QueueRemoveSlotEffect(self->bit0, PLAYER_EFFECTS, self->f0, 0);
        } else {
            return -1;
        }
        if (data_ov002_022cd664[self->bit0] == 1)
            data_ov002_022d008c[0x351] = 1;
        else
            Ov002_AskYesNoAboutCard(0x35, idx);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 1:
        if (data_ov002_022d008c[0x351] != 0)
            return 1;
        return -1;
    default:
        return 1;
    }
}
