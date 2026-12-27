/* func_0203a88c: optionally clear a linked owner-back-pointer, then under
 * IRQ-disable run the two per-frame updates (NNS_FndRemoveListObject,
 * Sound_FreeArchiveBlock — my own Sound_FreeArchiveBlock.c) and notify NNS_SndArcSetFileAddress
 * unless the packed 4-bit state (f14 bits 20-23) is one of 3 special
 * values. */
#include <nitro/os_irq.h>
#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>

typedef struct Obj0203a8dc {
    char         pad_8[0x8];
    void        *f8;   /* +0x8 */
    char         pad_14[0x14 - 0xc];
    unsigned int f14;  /* +0x14 */
} Obj0203a8dc;

extern void Sound_FreeArchiveBlock(void *obj, int flag);
extern char  data_0219c3b4[];

void func_0203a88c(Obj0203a8dc *obj) {
    if (obj->f8 != 0) {
        *(int *)((char *)obj->f8 + 4) = 0;
        obj->f8 = 0;
    }
    int field;
    unsigned int f14;
    int saved;
    saved = OS_DisableIrq();
    f14 = obj->f14;
    field = (f14 >> 20) & 0xf;
    NNS_FndRemoveListObject(data_0219c3b4, obj);
    Sound_FreeArchiveBlock(obj, 1);
    if (!(field == 0xc || field == 0xd || field == 0x6)) {
        NNS_SndArcSetFileAddress(f14, 0);
    }
    OS_RestoreIrq(saved);
}
