#include "../game/ov002_buttons.h"

extern char data_ov002_022d1830[];
extern int func_ov002_022ae5dc(unsigned short *active);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_SetCardTextView(int showText);
extern void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, unsigned short active);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_ConfirmFieldSelection(Ov002ActionMenu *self) {
    int flag = func_ov002_022ae5dc(&self->active);
    Ov002Selection value;

    value.raw = *(unsigned short *)(data_ov002_022d1830 + 0x90);
    int mode = flag ? 12 : 11;
    Ov002_RecordSelectedAction(value.location.player, value.location.area, value.location.index,
            mode);
    if (data_ov002_022d0e4c.cardText != 0) {
        Ov002_SetCardTextView(0);
    }
    Ov002_SetActionMenuActive(self, 0);
    if (flag == 0) {
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
}
