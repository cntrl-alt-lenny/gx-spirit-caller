#include <nitro/g3.h>
#include <nitro/gx.h>

extern char data_020ce380[];

extern int func_0208cf58(void);
extern void *Script_Open(void *p);
extern int Script_Start(int *p);
extern int Script_GetSharedValue(int idx);
extern int Script_SetSharedValue(unsigned int idx, unsigned int v);
extern int Script_Close(void *p);
extern void CardText_SetVisible(int arg1);

/* func_ov002_022b5180: arg1!=0 arms audio channel 0x60 + a full sound-hw
 * reset sequence (SOUNDCNT clear, master-vol registers, BG2/3 affine
 * param regs) and (re)creates obj->f0 via Script_Open if unset; arg1==0
 * tears down obj->f0 via Script_Close if set. Both paths converge on a
 * table[0] flag toggle (bit 2, set vs clear) and a final CardText_SetVisible(arg1).
 */
void func_ov002_022b5180(void *r0arg, int arg1) {
    int *obj = r0arg;

    if (arg1 != 0) {
        func_0208cf58();
        GX_SetBankForBG(0x60);
        GX_SetGraphicsMode(1, 0, 1);
        G3X_InitMtxStack();

        *(volatile unsigned short *)0x04000060 &= 0xffffcffd;
        *(volatile unsigned short *)0x04000060 =
            (*(volatile unsigned short *)0x04000060 & ~0x3000) | 0x10;
        G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);

        *(volatile unsigned int *)0x04000580 = 0xbfff0000;
        *(volatile unsigned int *)0x0400044c = 0;

        *(volatile unsigned short *)0x0400000c &= ~0x3;
        *(volatile unsigned short *)0x0400000c =
            (*(volatile unsigned short *)0x0400000c & 0x43) | 0xe00;
        *(volatile unsigned short *)0x0400000e &= ~0x3;
        *(volatile unsigned short *)0x0400000e =
            (*(volatile unsigned short *)0x0400000e & 0x43) | 0xf00;

        if (*obj == 0) {
            *obj = (int)Script_Open(data_020ce380);
        }

        Script_Start((int *)*obj);
        {
            int v = Script_GetSharedValue(0);
            Script_SetSharedValue(0, v | 4);
        }
    } else {
        if (*obj != 0) {
            Script_Close((void *)*obj);
            *obj = 0;
        }
        {
            int v = Script_GetSharedValue(0);
            Script_SetSharedValue(0, v & ~4);
        }
    }

    CardText_SetVisible(arg1);
}
