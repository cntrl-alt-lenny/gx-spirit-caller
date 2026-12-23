#include "../game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <nnsys/g3d_ge.h>
#include <nnsys/g3d_glb.h>

typedef struct { unsigned int a,b; char pad8[0x14]; struct {unsigned int low8:8;unsigned int:24;}; char pad20[4]; struct {unsigned int:17;unsigned int mid4:4;unsigned int:11;}; } state_t;
typedef struct { unsigned int a,b,c; } triple_020822a0_t;
typedef triple_020822a0_t triple_020822c8_t;
struct Mtx33 { int v[9]; };
struct Obj;
typedef struct { char pad[0xd54]; int value; } Game;
typedef struct { char pad[0x60]; unsigned short id; } Id;
typedef struct { int unused; unsigned int language:3; unsigned int:29; } Settings;
typedef struct { char pad[0xfc]; unsigned int flags; } Render;
extern Game data_02103fcc;
extern Id data_02104ccc;
extern int data_ov004_02291388[];
extern state_t data_02102bb0;
extern Settings data_02104e6c;
extern short data_020bee8c[];
extern triple_020822a0_t data_ov004_02200ba0[];
extern triple_020822a0_t data_ov004_02200bb8;
extern triple_020822c8_t data_ov004_02200b88;
extern struct Mtx33 data_021a1894;
extern Render data_021a17d8;
extern void func_02001cec(state_t *, int, int);
extern int func_0201d4dc(int);
extern int func_0202b0ac(int);
extern void func_0202ba40(int,int);
extern char *func_0202c06c(int id);
extern int func_020371b8(int,int,int,int);
extern void func_020821b8(const triple_020822a0_t *);
extern void func_020821e0(const triple_020822c8_t *);
extern void NNS_G3dDraw(struct Obj *);
extern void MTX_Identity33_(struct Mtx33 *);
extern void func_ov004_021d0088(int);
extern void func_ov004_021d0214(void);
extern void func_ov004_021d030c(int);
extern int func_ov004_021d86ac(void *,char *,int);
extern void func_ov004_021d8c6c(void *);
extern void func_ov004_021d9000(void *);
static inline int active(void) { if (data_ov004_02291388[0]) return 1; return 0; }
int func_ov004_021d3498(void) {
    signed char buf[0x100];
    triple_020822a0_t a;
    triple_020822c8_t b;
    struct Mtx33 m;
    Ov004Scene *s = &data_ov004_0220b2a0;
    int count;
    int id;
    count = data_02103fcc.value;
    id = data_02104ccc.id;
    int fade;
    int v;
    if (s->fade) return 0;
    if (s->frame >= 64 && active() == 0) {
        s->nextScreen = 0;
        s->step = 1;
        return 0;
    }
    if (s->frame < 32) {
        fade = s->frame - 20;
        if (fade < 0) fade = 0;
    } else {
        fade = 12;
        func_ov004_021d0088(id);
    }
    if (s->frame == 32) {
        func_02001cec(&data_02102bb0,26,7);
        func_0201d4dc(6);
        if (data_02104e6c.language) {
            char *format = func_0202c06c(216);
            int name = func_0202b0ac(id);
            OS_SPrintf(buf,(const signed char *)format,count,name);
        } else {
            char *format = func_0202c06c(216);
            int name = func_0202b0ac(id);
            OS_SPrintf(buf,(const signed char *)format,name,count);
        }
        func_ov004_021d86ac(data_ov004_02291388,buf,2);
        func_0202ba40(id,count);
        data_02103fcc.value = 0;
        func_020371b8(95,-1,0,1);
    }
    func_ov004_021d0214();
    func_ov004_021d8c6c(data_ov004_02291388);
    func_ov004_021d9000(data_ov004_02291388);
    v = s->frame - 32;
    if (v < 0) v = -v;
    if (v > 32) v = 32;
    func_ov004_021d030c(data_020bee8c[((v << 9) >> 4) * 2]);
    a = data_ov004_02200bb8;
    b = data_ov004_02200b88;
    MTX_Identity33_(&m);
    MI_Copy36B(&m,&data_021a1894);
    data_021a17d8.flags &= ~0xa4;
    func_020821b8(&a);
    func_020821e0(&b);
    NNS_G3dGlbFlushP();
    NNS_G3dDraw((struct Obj *)data_ov004_0220b2a0.modelState);
    s->frame++;
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    *(volatile int *)0x04000540 = 0;
    G2x_SetBlendAlpha_((int *)0x04000050,1,63,16,0);
    *(volatile int *)0x04001018 = ((12-fade) << 18) & 0x01ff0000;
    G2x_SetBlendAlpha_((int *)0x04001050,4,63,fade,16-fade);
    return 0;
}
