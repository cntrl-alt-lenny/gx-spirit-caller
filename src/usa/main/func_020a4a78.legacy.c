/* func_020a4a78: the parent-side callback of the wireless library: one event
 * record per finished request, dispatched on its request number. It starts the
 * next request (func_020a34e8 reports a request that could not start) and
 * passes the news on to the library user's callback. */
#include <nitro/os_time.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The record is the same one func_020a4104 receives; its tail depends on the request. */
typedef struct {
    u16 type;
    u16 status;
    u16 code;
    u16 f6;
    union {
        void *data;
        struct {
            u16 state;
            u16 mask;
        } s;
    } f8;
    int fc;
    u16 player;
} Event;

typedef struct {
    int f_0;
    u16 f_4;
    char pad6[14];
    u16 f_14;
    char pad16[30];
    u16 f_34, f_36;
} ctx_0209eee0_t;

typedef struct {
    ctx_0209eee0_t params;
    u8 pad38[8];
    u8 buffer[0x4c4];
    void *f504;
    void *f508;
    u8 f50c;
    u8 f50d;
    u8 pad50e[0xa];
    u16 f518;
    u16 f51a;
    void (*fn)(int event, void *arg);
    u16 *f520;
    u16 f524;
    u16 f526;
    u16 f528;
    u16 f52a;
    u16 f52c;
} Work;

typedef struct {
    u8 pad0[0x1316];
    u16 f1316;
    u8 pad1318[4];
    int f131c;
    int f1320;
    u8 pad1324[0x1c4];
    int slots[15];
    u8 pad1524[0x5fa4];
    int f74c8;
} Shared;

extern Work *data_021a9818;
extern Shared *data_021a981c;
extern int data_02102620;

extern void func_02093b08(void);
extern int WM_SetPortCallback(int id, void (*cb)(Event *), int arg);
extern int WM_SetIndCallback(void *arg);
extern int WMi_StartParentEx(void *a0, int a1);
extern int WM_SetParentParameter(int arg0, ctx_0209eee0_t *c);
extern int WM_End(int a0);
extern int WM_StartMPEx(void *a0, void *a1, int a2, int a3, u16 a4, u16 a5, u16 a6, int a7, int a8, int a9, int a10);
extern int WM_SetBeaconIndication(int a, int b);
extern void func_020a34e8(u16 a, int b);
extern void MBi_OnInitializeDone(void);
extern int func_020a5364(void);

void func_020a4a78(Event *ev) {
    switch (ev->type) {
    case 0:
        if (ev->status != 0) {
            data_021a9818->fn(0x100, ev);
        } else {
            MBi_OnInitializeDone();
        }
        break;
    case 0x1d:
        if (ev->status != 0) {
            data_021a9818->fn(0x100, ev);
        } else {
            func_020a34e8(7, WM_SetParentParameter((int)func_020a4a78, &data_021a9818->params));
        }
        break;
    case 7:
        data_021a9818->fn(0x15, ev);
        func_020a34e8(0x19, WM_SetBeaconIndication((int)func_020a4a78, 1));
        break;
    case 0x19:
        if (ev->status != 0) {
            data_021a9818->fn(0x100, ev);
        } else {
            func_020a34e8(8, WMi_StartParentEx(func_020a4a78, data_02102620));
        }
        break;
    case 8:
        if (ev->status != 0) {
            data_021a9818->fn(0x100, ev);
            break;
        }
        switch (ev->f8.s.state) {
        case 0:
            data_021a9818->f52a = 0;
            data_021a9818->f528 = 0;
            break;
        case 7:
            if (data_021a9818->f526 == 1) return;
            data_021a9818->f52a |= 1 << ev->player;
            data_021a9818->fn(0, ev);
            if (data_021a9818->f528 == 0 && data_021a981c->f131c == 0) {
                data_021a981c->f131c = 1;
                /* the plain comparison, without ? 1 : 0, does not match */
                func_020a34e8(14, WM_StartMPEx(func_020a4a78, data_021a9818->f504, data_021a9818->f51a,
                    (int)data_021a9818->buffer, data_021a9818->f518, data_021a9818->f52c == 0 ? 1 : 0,
                    0, 0, 0, 1, 1));
            } else if (func_020a5364() != 0) {
                data_021a9818->fn(0x19, 0);
            }
            break;
        case 9:
            data_021a9818->f52a &= ~(1 << ev->player);
            data_021a9818->fn(1, ev);
            break;
        case 2:
            if (data_021a9818->f526 == 1) return;
            data_021a9818->fn(0x1c, ev);
            break;
        case 0x1a:
            return;
        default:
            data_021a9818->fn(0x100, ev);
            break;
        }
        break;
    case 14:
        data_021a981c->f131c = 0;
        switch (ev->code) {
        case 10:
            data_021a9818->f528 = 1;
            data_021a9818->fn(0x19, 0);
            break;
        case 11:
            data_021a9818->fn(3, ev->f8.data);
            break;
        default:
            data_021a9818->fn(0x100, ev);
            break;
        }
        break;
    case 15:
        if (data_021a981c->f74c8 != 0) {
            u32 used = 0;
            u32 i;
            for (i = 0; i < 15; i++) {
                if (data_021a981c->slots[i] != 0) {
                    used++;
                    if (used >= 2) break;
                }
            }
            if (used == 1) OS_SpinWait(0x32c8);
        }
        data_021a9818->f50c = 0;
        if (ev->status == 0) {
            data_021a9818->fn(2, ev);
            data_021a9818->fn(0x19, 0);
        } else if (ev->status == 10) {
            data_021a9818->fn(0x2a, ev);
        } else {
            data_021a9818->fn(0x13, ev);
            data_021a9818->fn(0x19, 0);
        }
        break;
    case 1:
        if (data_021a981c->f1320 == 0) {
            if (ev->status != 0) {
                data_021a9818->f526 = 0;
                data_021a9818->fn(0x100, ev);
            } else {
                data_021a9818->f52a = 0;
                data_021a9818->f528 = 0;
                func_020a34e8(2, WM_End((int)func_020a4a78));
            }
            break;
        }
        WM_SetPortCallback(1, 0, 0);
        WM_SetIndCallback(0);
        /* fall through */
    case 2:
        if (ev->status != 0) {
            data_021a9818->f526 = 0;
            data_021a9818->fn(0x100, ev);
        } else {
            data_021a9818->f50d = 0;
            data_021a981c->f1316 = 0;
            data_021a9818->fn(0x11, ev);
        }
        break;
    case 13:
        if (ev->status != 0) return;
        data_021a9818->f52a &= ~ev->f8.s.mask;
        break;
    case 0x80:
        switch (ev->code) {
        case 0x10:
            data_021a9818->fn(0x1d, ev);
            break;
        case 0x11:
            data_021a9818->fn(0x1f, ev);
            break;
        case 0x12:
            data_021a9818->fn(0x20, ev);
            break;
        case 0x13:
            data_021a9818->fn(0x21, ev);
            break;
        case 0x16:
            func_02093b08();
            break;
        case 0x17:
            break;
        }
        break;
    default:
        data_021a9818->fn(0x100, ev);
        break;
    }
}
