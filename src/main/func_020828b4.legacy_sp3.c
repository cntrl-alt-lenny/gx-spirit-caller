typedef struct Context Context;
typedef struct { char pad[0x10]; unsigned int flags; char pad2[0x18]; unsigned short x,y; } Object;
struct Context { unsigned char *pc; char p4[4]; unsigned int flags; char pc0[0x34]; void (*callback)(Context *); char pc44[0x55]; unsigned char mode; char p9a[0x16]; Object *obj; char pb4[0x24]; unsigned char *data; };
typedef struct { int a,b; } Pair;
typedef struct { char pad[0xfc]; unsigned int flags; } State;
extern Pair data_021021e0;
extern int data_02102210[];
extern State data_021a18b8;
extern int data_021a1998[], data_021a1974[];
extern int *func_02082198(void);
extern void func_02084e0c(int cmd, void *src, int n);
extern void func_02084fe0(void);
extern void func_020852fc(void *a0, void *a1);
extern int func_0208e664(int *out);
static inline unsigned int packTexCoord(int s, int t)
{
    return (unsigned short)(short)(s >> 8) | ((unsigned short)(short)(t >> 8) << 16);
}

void func_020828b4(Context *c) {
    int mode, skip;
    int a,b;
    int initial[12];
    int matrix[16];
    int tmp0,tmp1,tmp2,tmp3;
    if (!(c->flags & 0x200) && (c->flags & 1)) {
        func_020852fc(initial, 0);
        tmp0=0x1e; func_02084e0c(0x13,&tmp0,1);
        if ((c->obj->flags & 0xc0000000) != 0xc0000000) {
            c->obj->flags &= 0x3fffffff;
            c->obj->flags |= 0xc0000000;
            data_021021e0.b=c->obj->flags;
            func_02084e0c(data_021021e0.a,&data_021021e0.b,1);
        }
        mode = c->callback ? c->mode : 0;
        if (mode == 1) {
            c->flags &= ~0x40; c->callback(c);
            mode = c->callback ? c->mode : 0;
            skip = c->flags & 0x40;
        } else skip=0;
        if (!skip) {
            a=c->obj->x; b=c->obj->y;
            data_02102210[0]=a<<15; data_02102210[5]=(-b)<<15;
            data_02102210[12]=a<<15; data_02102210[13]=b<<15;
            func_02084e0c(0x16,data_02102210,0x10);
        }
        if (mode == 2) {
            c->flags &= ~0x40; c->callback(c);
            mode = c->callback ? c->mode : 0;
            skip=c->flags & 0x40;
        } else skip=0;
        if (!skip) {
            unsigned char *base=c->data;
            unsigned char *table=base+4+*(unsigned short *)(base+10);
            unsigned char *entry=base+*(unsigned int *)(table+*(unsigned short *)table*c->pc[1]+4);
            unsigned short flags=*(unsigned short *)(entry+0x1e);
            if (flags & 0x2000) {
                unsigned char *p=entry+0x2c;
                if (!(flags & 2)) p+=8;
                if (!(flags & 4)) p+=4;
                if (!(flags & 8)) p+=8;
                func_02084e0c(0x18,p,0x10);
            }
        }
        if (mode == 3) { c->flags &= ~0x40; c->callback(c); skip=c->flags & 0x40; } else skip=0;
        if (!skip) {
            if (data_021a18b8.flags & 1) {
                func_02084e0c(0x1c,data_021a1998,3);
                func_02084e0c(0x1a,data_021a1974,9);
                func_02084e0c(0x19,initial,12);
            } else if (data_021a18b8.flags & 2) {
                func_02084e0c(0x19,initial,12);
            } else {
                func_02084e0c(0x19,func_02082198(),12);
                func_02084e0c(0x19,initial,12);
            }
            func_02084fe0();
            *(int *)0x04000440=0; *(int *)0x04000444=0; *(int *)0x04000454=0;
            while (func_0208e664(matrix)) {}
            *(int *)0x04000448=1; *(int *)0x04000440=3;
            func_02084e0c(0x16,matrix,0x10);
            tmp1 = packTexCoord(matrix[12] >> 4, matrix[13] >> 4);
            func_02084e0c(0x22,&tmp1,1);
        }
        tmp2=2; func_02084e0c(0x10,&tmp2,1);
        tmp3=0x1e; func_02084e0c(0x14,&tmp3,1);
    }
    c->pc+=3;
}
