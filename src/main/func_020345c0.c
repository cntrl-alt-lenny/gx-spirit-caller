/* func_020345c0 — subsystem init: zero fields + chained setup calls */
#include "game/packet_queue.h"

typedef struct {
    unsigned char _pad_00[0x30];
    int f30;              /* +0x30 */
    int f34;              /* +0x34 */
    int f38;              /* +0x38 */
    int f3c;              /* +0x3c */
    unsigned char _pad_40[0x40 - 0x40];
} Obj_020345c0;

extern void func_02034174(Obj_020345c0 *p);
extern int  Wifi_SetUpGameSession(Obj_020345c0 *p);
extern void func_02093bfc(void);
extern void *func_02031eac(void);
extern void *func_0203268c(void);
extern void func_02032074(void *a, Allocate alloc, Release cb2);
extern void func_02033038(void *obj, void (*value)(int, unsigned char *, unsigned int));
extern void func_02032f90(void *obj, void (*value)(void));
extern void func_02033000(void *obj, void (*value)(int, int));
extern void func_02032fac(void *obj, void (*value)(int, int));
extern void func_02034754(void *self, int n);
extern void *func_0203459c(int a, int b);
extern void func_020345ac(void *p);
extern void func_020341b0(int ctx, unsigned char *buf, unsigned int size);
extern void func_02034238(void);
extern void func_02034270(int idx, int set);
extern void func_02034320(int p, int idx);

int func_020345c0(Obj_020345c0 *p)
{
    func_02034174(p);
    p->f30 = 0;
    p->f34 = 0;
    p->f3c = 0;
    p->f38 = 0;
    if (Wifi_SetUpGameSession(p) < 0) {
        func_02093bfc();
        return -1;
    }
    PacketQueue_Create(PacketQueue_GetCurrent(), func_0203459c, func_020345ac, 0x800);
    func_02032074(func_02031eac(), func_0203459c, func_020345ac);
    func_02033038(func_0203268c(), func_020341b0);
    func_02032f90(func_0203268c(), func_02034238);
    func_02033000(func_0203268c(), func_02034270);
    func_02032fac(func_0203268c(), func_02034320);
    func_02034754((char *)p + 0x40, 0x400);
    return 0;
}
