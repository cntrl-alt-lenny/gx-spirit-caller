#include <nitro/types.h>
#include <nitro/fs_inner.h>

void FSi_SeekDirDirect(void *context, s32 index) {
    u8 *p = (u8 *)context;
    *(s32 *)(p + 0xc) = *(s32 *)(p + 0xc) | 0x4;
    *(s32 *)(p + 0x30) = *(s32 *)(p + 0x8);
    *(s32 *)(p + 0x38) = 0;
    *(u16 *)(p + 0x36) = 0;
    *(u16 *)(p + 0x34) = (u16)index;
    FSi_TranslateCommand(context, 2);
}
