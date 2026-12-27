/* func_02034570 — subsystem init: zero fields + chained setup calls */
#include "../game/packet_queue.h"

typedef struct {
    unsigned char _pad_00[0x30];
    int f30;              /* +0x30 */
    int f34;              /* +0x34 */
    int f38;              /* +0x38 */
    int f3c;              /* +0x3c */
    unsigned char _pad_40[0x40 - 0x40];
} Obj_020345c0;

extern void func_02034124(Obj_020345c0 *p);
extern int  Wifi_SetUpGameSession(Obj_020345c0 *p);
extern void func_02093b08(void);
extern void *func_02031e58(void);
extern void *func_02032638(void);
extern void func_02032020(void *a, Allocate alloc, Release cb2);
extern void func_02032fe4(void *obj, void (*value)(int, unsigned char *, unsigned int));
extern void func_02032f3c(void *obj, void (*value)(void));
extern void func_02032fac(void *obj, void (*value)(int, int));
extern void func_02032f58(void *obj, void (*value)(int, int));
extern void func_02034704(void *self, int n);
extern void *func_0203454c(int a, int b);
extern void func_0203455c(void *p);
extern void func_02034160(int ctx, unsigned char *buf, unsigned int size);
extern void func_020341e8(void);
extern void func_02034220(int idx, int set);
extern void func_020342d0(int p, int idx);

int func_02034570(Obj_020345c0 *p)
{
    func_02034124(p);
    p->f30 = 0;
    p->f34 = 0;
    p->f3c = 0;
    p->f38 = 0;
    if (Wifi_SetUpGameSession(p) < 0) {
        func_02093b08();
        return -1;
    }
    PacketQueue_Create(PacketQueue_GetCurrent(), func_0203454c, func_0203455c, 0x800);
    func_02032020(func_02031e58(), func_0203454c, func_0203455c);
    func_02032fe4(func_02032638(), func_02034160);
    func_02032f3c(func_02032638(), func_020341e8);
    func_02032fac(func_02032638(), func_02034220);
    func_02032f58(func_02032638(), func_020342d0);
    func_02034704((char *)p + 0x40, 0x400);
    return 0;
}
