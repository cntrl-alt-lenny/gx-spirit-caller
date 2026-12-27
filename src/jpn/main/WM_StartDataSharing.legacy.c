#include <nitro/mi.h>
#include <nitro/wm.h>
#include <nitro/wm_state.h>

typedef unsigned short u16;
typedef struct Event Event;
typedef struct State {
    u16 data[4][0x100];
    u16 values[4];
    u16 index;
    u16 completed;
    u16 unknown;
    u16 mask;
    u16 stride;
    u16 count;
    u16 size;
    u16 id;
    u16 mode;
    u16 pad;
    u16 status;
} State;

extern int WMi_GetMPReadyAIDs(void);
extern int WM_SetPortCallback(int id, void (*cb)(Event *), int arg);
extern int WM_SetMPDataToPortEx(void (*callback)(Event *), void *a1, void *data, unsigned int size,
    unsigned short a4, unsigned short a5, unsigned short a6);
extern void WmDataSharingReceiveCallback_Child(Event *event);
extern void WmDataSharingReceiveCallback_Parent(Event *event);
extern void WmDataSharingSetDataCallback(Event *event);
extern unsigned char func_020a66a4(unsigned int x);

int WM_StartDataSharing(State *p, unsigned int id, unsigned int mask, int stride, int mode) {
    int bit;
    int peers = 1;
    int rc;
    int i;
    u16 *buf;
    int count;
    u16 enabled;

    rc = WMi_CheckStateEx(2, 9, 10);
    if (rc != 0) {
        return rc;
    }
    if (p == 0) {
        return 6;
    }
    if (id >= 16) {
        return 6;
    }
    if (mask == 0) {
        return 6;
    }
    bit = WM_GetAID();
    if (bit == 0) {
        peers = WMi_GetMPReadyAIDs();
    }
    MIi_CpuClearFast(0, p, 0x820);
    p->index = 0;
    p->completed = 0;
    p->unknown = 0;
    p->stride = stride;
    p->id = id;
    p->mask = 0;
    p->mode = mode != 0;
    enabled = (u16)(mask | (1 << bit));
    p->mask = enabled;
    count = func_020a66a4(enabled);
    p->count = count;
    p->size = stride * count;
    if (p->size > 0x1fc) {
        p->mask = 0;
        return 6;
    }
    p->size += 4;
    p->status = 1;
    if (bit == 0) {
        for (i = 0; i < 4; i++) {
            p->data[i][0] = p->mask & (peers | 1);
        }
        WM_SetPortCallback(id, WmDataSharingReceiveCallback_Parent, (int)p);
        for (i = 0; i < (p->mode == 1 ? 2 : 1); i++) {
            u16 ready;

            p->index = (p->index + 1) & 3;
            ready = p->mask & peers;
            rc = WM_SetMPDataToPortEx(WmDataSharingSetDataCallback, p, p->data[i], p->size, ready,
                p->id, 1);
            if (rc == 7) {
                p->values[i] = 0xffff;
                p->completed = (p->completed + 1) & 3;
            } else if (rc != 0 && rc != 2) {
                p->status = 5;
                return 1;
            }
        }
    } else {
        p->completed = 3;
        WM_SetPortCallback(id, WmDataSharingReceiveCallback_Child, (int)p);
    }
    return 0;
}
