#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    u8 pad[0x3c];
    u16 field3c;
    u8 tail[0x82];
} Record;

typedef struct {
    u8 mode;
    u8 value;
    u8 data[0x50];
} Options;

typedef struct {
    u8 pad0[0x2140];
    u8 record[0x2e];
    u16 flags;
    u16 resultFlags;
    u8 pad1[0x8e];
    u8 data[0x50];
    u8 mode;
    u8 value;
    u8 pad2[0xe];
    int state;
    u8 pad3[0x1c];
    u16 result;
} Context;

extern Context *gWcmWork; /* The primitive returns the saved interrupt mask in r0. */
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern unsigned int WCM_UpdateOption(unsigned int flags);
extern void WcmWmcbCommon(void *self);
extern int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e);

int WCM_ConnectAsync(Record *record, Options *options, unsigned int flags) {
    int mask = OS_DisableIrq();
    Context *ctx = gWcmWork;

    if (ctx == 0) {
        OS_RestoreIrq(mask);
        return 1;
    }
    switch (ctx->state) {
    case 3:
        if (record == 0) {
            OS_RestoreIrq(mask);
            return 1;
        }
        if (record->field3c != 0) {
            OS_RestoreIrq(mask);
            return 1;
        }
        if (options != 0) {
            if (options->mode >= 4 || options->value >= 4) {
                OS_RestoreIrq(mask);
                return 1;
            }
            gWcmWork->mode = options->mode;
            gWcmWork->value = options->value;
            if (gWcmWork->mode == 0) {
                MI_CpuFill8(gWcmWork->data, 0, 0x50);
            } else {
                func_02094688(options->data, gWcmWork->data, 0x50);
            }
        } else {
            MI_CpuFill8(ctx->data, 0, 0x52);
        }
        func_02094688(record, gWcmWork->record, 0xc0);
        gWcmWork->resultFlags = gWcmWork->flags | 3;
        WCM_UpdateOption(flags);
        break;
    case 8:
        OS_RestoreIrq(mask);
        return 2;
    case 9:
        OS_RestoreIrq(mask);
        return 0;
    default:
        OS_RestoreIrq(mask);
        return 1;
    }
    switch (WM_SetLifeTime((int)WcmWmcbCommon, 0xffff, 0x50, 0xffff, 0xffff)) {
    case 2:
        WcmSetPhase(8);
        gWcmWork->result = 5;
        break;
    case 8:
        OS_RestoreIrq(mask);
        return 4;
    case 3:
    default:
        WcmSetPhase(11);
        OS_RestoreIrq(mask);
        return 7;
    }
    OS_RestoreIrq(mask);
    return 3;
}
