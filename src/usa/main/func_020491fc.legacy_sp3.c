#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef struct Conn Conn;
typedef struct { int words[0x81]; } Result;
typedef void (*ResultCb)(Conn **pp, Result *res, void *user);
typedef struct { void *buf; int field4; const u8 *name; } Request;
extern int func_02055bfc(Conn **pp, void *buf, int a2, int a3, ResultCb cb, void *user);
extern void func_020482a0(Conn **pp, Result *res, void *user);
extern u8 data_020ff848[];
int func_020491fc(Conn **pp, Request *req, int unused2) {
    if (strcmp(req->name, data_020ff848) != 0) return 0;
    func_02055bfc(pp, req->buf, 0, 0, func_020482a0, 0);
    return 1;
}
