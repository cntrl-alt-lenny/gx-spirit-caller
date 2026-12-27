/* Ov002_CanActivateSendFaceUpUmi: guard on cf26c[bit0*0x868]!=0, then
 * func_ov002_021c23ac(bit0, 10); on success, re-read self->b0 fresh, look
 * up the cf16c row's +0xf8 slot id, and tail-call Card_HasSameName(id, 0x10f4). */
#include "ov002_core.h"

extern char data_ov002_022cf26c[];
extern int func_ov002_021c23ac(int player, int index);
extern int Card_HasSameName(int first, int second);

int Ov002_CanActivateSendFaceUpUmi(struct Ov002Self *self) {
    int bit0 = self->b0;
    int off = (bit0 & 1) * 0x868;

    if (*(unsigned short *)(data_ov002_022cf26c + off) == 0)
        return 0;
    if (func_ov002_021c23ac(bit0, 10) == 0)
        return 0;

    {
        int bit0b = self->b0;
        int offb = (bit0b & 1) * 0x868;
        int id = ((struct Ov002Slot *)(data_ov002_022cf16c + offb + 0xf8))->id;
        return Card_HasSameName(id, 0x10f4);
    }
}
