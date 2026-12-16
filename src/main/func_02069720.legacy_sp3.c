#include "runtime/intrinsics.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct obj_020698fc obj_020698fc_t;
typedef struct { char _0[8]; void *table; } obj_02069de4_t;
struct S0206b670_Obj;
typedef struct Obj Obj;

typedef struct obj_02069720 {
    char _0[0x7c];
    unsigned char *buf;
    int remain;
    char _84[0x42c];
    int h4b0;
} obj_02069720_t;

extern char data_02101d98[];
extern char data_02101db0[];
extern int func_02054cf8(int unused0, int unused1, int unused2, int unused3);
extern int func_020698fc(obj_020698fc_t *o, unsigned char *p, int len);
extern int func_020699f4(struct S0206b670_Obj *o, unsigned char *p, int len);
extern int func_02069a84(Obj *o, u8 *p, int len);
extern int func_02069c14(Obj *o, u8 *p, int len);
extern int func_02069de4(obj_02069de4_t *o, unsigned char *p, int len);
extern void func_0206b258(unsigned char *ctx);
extern void func_020a6d54(const char *expr, const char *file, const char *func, int line);
extern signed char *func_020a7388(signed char *dst, signed char *src, int n);

int func_02069720(obj_02069720_t *o) {
    int ret = 0;
    unsigned short n;
    u8 *p;

    while (o->remain >= 3) {
        __memcpy(&n, o->buf, 2);
        n = ((n >> 8) & 0xff) | ((n << 8) & 0xff00);
        if (n > 0x1000) {
            ret = 4;
            break;
        }
        if (o->remain < n) {
            return 0;
        }
        p = o->buf;
        switch ((signed char)p[2]) {
        case 1:
            ret = func_02069de4((obj_02069de4_t *)o, p + 3, n - 3);
            break;
        case 2:
            ret = func_020698fc((obj_020698fc_t *)o, p + 3, n - 3);
            break;
        case 3:
            if (func_02054cf8(o->h4b0, (int)p, n, 0) <= 0) {
                return 3;
            }
            break;
        case 4:
            ret = func_020699f4((struct S0206b670_Obj *)o, p + 3, n - 3);
            break;
        case 5:
            ret = func_02069a84((Obj *)o, p + 3, n - 3);
            break;
        case 6:
            ret = func_02069c14((Obj *)o, p + 3, n - 3);
            break;
        }
        o->remain -= n;
        if (o->remain < 0) {
            func_020a6d54(data_02101d98, data_02101db0, 0, 0x5b4);
        }
        if (o->remain != 0 && o->buf != 0) {
            func_020a7388((signed char *)o->buf, (signed char *)o->buf + n, o->remain);
        }
        if (ret != 0) {
            break;
        }
    }
    if (ret != 0) {
        func_0206b258((unsigned char *)o);
    }
    return ret;
}
