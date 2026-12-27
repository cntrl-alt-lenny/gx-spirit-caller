#include <nitro/mi.h>
#include <nitro/wm.h>
#include <nitro/wm_state.h>

typedef unsigned short u16;
typedef struct State {
    u16 blocks[4][256];
    u16 values[4];
    u16 index, next, read, mask, stride, field812, size, field816, mode, field81a, status;
} State;

typedef struct Event Event;
extern int WMi_GetMPReadyAIDs(void);
extern int WM_SetMPDataToPortEx(int callback, int a1, void *data, unsigned int size,
        unsigned short a4,
    unsigned short a5, unsigned short a6);
extern void WmDataSharingSendDataSet(State *s, int flag);
extern void WmDataSharingReceiveData(State *s, int bit, void *src);
extern void WmDataSharingSetDataCallback(Event *event);

int WM_StepDataSharing(State *s, void *out, void *block) {
    int result = WMi_CheckStateEx(2, 9, 10);
    int kind, bits, copied, flag;
    u16 slot;

    if (result != 0) {
        return result;
    }
    if (s == 0) {
        return 6;
    }
    if (out == 0) {
        return 6;
    }
    if (block == 0) {
        return 6;
    }
    kind = WM_GetAID();
    if (kind == 0) {
        bits = WMi_GetMPReadyAIDs();
    }
    if (s->status == 5) {
        return 1;
    }
    if (s->status != 1 && s->status != 4) {
        return 3;
    }
    result = 5;
    if (kind == 0) {
        copied = 0;
        flag = 0;
        if (s->status == 4) {
            s->status = 1;
            slot = (s->index + 3) & 3;
            kind = WM_SetMPDataToPortEx((int)WmDataSharingSetDataCallback, (int)s, s->blocks[slot],
                s->size, (u16)(s->mask & bits), s->field816, 1);
            if (kind == 7) {
                s->values[slot] = 0xffff;
                s->next = (s->next + 1) & 3;
            } else if (kind != 0 && kind != 2) {
                s->status = result;
                return 1;
            }
        }
        if (s->read != s->next) {
            s->blocks[s->read][0] |= 1;
            MIi_CpuCopy16(s->blocks[s->read], block, 0x200);
            copied = 1;
            result = 0;
            s->field81a = s->values[s->read];
            s->read = (s->read + 1) & 3;
            if (s->mode == 0 && bits != 0 && s->blocks[s->index][0] == 1) {
                flag = copied;
            } else {
                flag = 0;
            }
        }
        WmDataSharingSendDataSet(s, 0);
        if (copied != 0) {
            WmDataSharingReceiveData(s, 0, out);
            if (s->mode == 0) {
                WmDataSharingSendDataSet(s, flag);
            }
        }
    } else {
        copied = 0;
        if (s->status == 4) {
            s->status = 1;
            copied = 1;
        } else if (s->read != s->index) {
            if (!(s->blocks[s->read][0] & 1)) {
                s->blocks[s->read][0] |= 1;
            } else {
                MIi_CpuCopy16(s->blocks[s->read], block, 0x200);
                copied = 1;
                result = 0;
                s->field81a = s->values[s->read];
                s->read = (s->read + 1) & 3;
            }
        }
        if (copied != 0) {
            char *p = (char *)s->blocks[s->next] + 0x20;

            MIi_CpuCopy16(out, p, s->stride);
            kind = WM_SetMPDataToPortEx((int)WmDataSharingSetDataCallback, (int)s, p, s->stride,
                s->mask, s->field816, 1);
            s->next = (s->next + 1) & 3;
            if (kind != 2 && kind != 0) {
                s->status = 5;
                result = 1;
            }
        }
    }
    return result;
}
