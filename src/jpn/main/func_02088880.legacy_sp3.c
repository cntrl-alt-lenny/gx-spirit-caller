typedef struct { int f0,f4,f8,fc; } T_0208b0d0;
struct Func0208b0a4Self { int f0,f4,f8,f12; };
typedef struct Context {
    int active, mode, kind;
    char *first, *second;
    unsigned int size;
    int count, index;
    int mask, mask2, mask3, slot;
    int divisor;
    void (*callback)(char *, char *, int, int, int);
    int extra;
    union {
        T_0208b0d0 initial;
        struct Func0208b0a4Self ramp;
    } sub;
    int field4c, height;
} Context;

extern Context data_021a516c;
extern void func_02087240(int);
extern int func_02087260(void);
extern void func_020872a4(unsigned int);
extern int func_020872c0(int);
extern int func_02087314(int);
extern void func_020885b8(Context *);
extern void func_0208afbc(struct Func0208b0a4Self *, int, int);
extern void func_0208afe8(T_0208b0d0 *);
extern void func_0209281c(void *, unsigned int);
extern void func_02094ce4(int,int,int,int);
extern void func_02094d9c(int,int,int,int,int,int,int,int,int,int);
extern void func_02094eac(int,int,int,int,int);
extern void func_02094ef0(int,int,int,int,int,int,int);
extern void func_02094fac(int,int,int,int);
extern unsigned int _u32_div_f(unsigned int,unsigned int);
int func_02088880(int mode, char *a, char *b, unsigned int size, int kind, int x, int y, int flag, int divisor1, int height, int p, int q, int divisor2, void (*enabled)(char *, char *, int, int, int), int extra)
{
    int mask = 0, slot = -1, width, offset, is8;
    enum { PCM8, PCM16 } fmt;
    int inv;
    unsigned int length;
    Context *s = &data_021a516c;

    func_0209281c(a, size);
    func_0209281c(b, size);

    is8 = kind == 1;
    width = 0xffb0ff / divisor1;
    if (enabled != 0) {
        int blocks; unsigned int amount = size;
        if (!is8) amount >>= 1;
        width = (width + 16) & ~31;
        blocks = width >> 5;
        offset = blocks * _u32_div_f(amount, divisor2);
        length = 32; if (!is8) length >>= 1; length *= blocks;
    }
    fmt = is8 ? PCM8 : PCM16;
    inv = is8 ? 1 : 0;
    if (mode != 2) mask = 10;
    if (enabled != 0) {
        slot = func_02087260();
        if (slot < 0) return 0;
    }
    if (!func_020872c0(3)) {
        if (slot >= 0) func_02087240(slot);
        return 0;
    }
    if (!func_02087314(10)) {
        if (slot >= 0) func_02087240(slot);
        func_020872a4(3);
        return 0;
    }

    func_02094d9c(1,fmt,(int)a,flag ? 1 : 2,0,size >> 2,height,0,width,p);
    func_02094ef0(0,inv,(int)a,size >> 2,flag,x,y);
    func_02094d9c(3,fmt,(int)b,flag ? 1 : 2,0,size >> 2,height,0,width,q);
    func_02094ef0(1,inv,(int)b,size >> 2,flag,x,y);
    if (slot >= 0) func_02094eac(slot,offset+length,offset,(int)func_020885b8,(int)s);
    if (mode == 1) func_02094ce4(1,2,1,1);
    func_02094fac(mask,3,slot >= 0 ? 1 << slot : 0,0);
    s->active=1; s->mode=mode; s->mask=10; s->mask2=mask; s->mask3=3; s->slot=slot;
    s->kind=kind; s->first=a; s->second=b; s->size=size;
    s->count=_u32_div_f(size,divisor2); s->index=0;
    s->divisor=divisor2; s->callback=enabled; s->extra=extra; s->height=height;
    func_0208afe8(&s->sub.initial);
    func_0208afbc(&s->sub.ramp,height << 8,1);
    s->field4c=0;
    return 1;
}
