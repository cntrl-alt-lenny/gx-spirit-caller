#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"

struct S02241fec {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int gOv002_Chain[];
extern int gOv002_PlayerTypes[];
extern int data_ov002_022d008c[];

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern void Ov002_AppendEffectChoice(Ov002Effect *effect, unsigned short value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_AskYesNoAboutCard(int question, int copy);

int Ov002_ChooseLinkedCopyFromEffect(struct S02241fec *self) {
    int idx;
    switch (gOv002_Chain[0x16e]) {
    case 0:
        idx = Ov002_GetSlotEffectValue(self->bit0, PLAYER_EFFECTS, 0x1415);
        if (idx >= 0) {
            Ov002_FindCard(idx);
            Ov002_AppendEffectChoice((Ov002Effect *)self, (unsigned short)idx);
            Ov002_QueueRemoveSlotEffect(self->bit0, PLAYER_EFFECTS, self->f0, 0);
        } else {
            return -1;
        }
        if (gOv002_PlayerTypes[self->bit0] == 1)
            data_ov002_022d008c[0x351] = 1;
        else
            Ov002_AskYesNoAboutCard(0x35, idx);
        gOv002_Chain[0x16e]++;
        return 0;
    case 1:
        if (data_ov002_022d008c[0x351] != 0)
            return 1;
        return -1;
    default:
        return 1;
    }
}
