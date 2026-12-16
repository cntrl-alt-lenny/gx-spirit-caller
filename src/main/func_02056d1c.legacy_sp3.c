typedef struct { int a, b; } Pair;
typedef struct registry_t { char pad[0x1ac]; Pair cb2, cb100, cb1, cb101; char pad2[0x264]; int serial; } registry_t;
typedef struct { int key, x4, detail, xc, token, count, x18; } Entry;
typedef struct { int serial, x4, x8, xc; unsigned int address; int port; } Detail;
typedef struct { int a, b; int text; } Msg;
typedef struct { int a, b; char text[0x404]; } BigMsg;
typedef struct { int a, b; char text[0x100]; } SmallMsg;
typedef struct Owner Owner;
typedef struct Src Src;
extern int func_020453e8(int a);
/* This caller supplies only r0, unlike the four-argument thunk definition. */
extern int func_020453b4();
/* The original caller consumes r0; the existing void definition loses that return. */
extern int func_02054b9c(int *out);
extern int func_020552dc(void *self);
extern int func_02056b38(registry_t **pp, int key, int a2, int a3);
extern int func_02058528(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void func_020585d4(Owner **pp, int arg, int kind);
extern int func_0205d6f8(char **pp, int key);
extern int func_0205ffc0(void *p, char *msg);
extern void func_0205ffd4(int *a0, int a1, int a2);
extern int func_020602c4(char *src, char *key, char *dst, int n);
extern void func_020604b0(char *dst, char *src, int n);
extern int func_020aaddc(const char *s);
extern char *func_020aadf8(char *dst, const char *src);
extern unsigned char *func_020ab0c4(unsigned char *haystack, const unsigned char *needle);
extern int func_020ace00(const char *s);

extern char data_020fffec[], data_020ffff8[], data_02100000[], data_02100030[], data_02100034[], data_0210003c[], data_0210004c[], data_02100058[], data_0210005c[], data_02100064[], data_0210006c[], data_02100074[], data_02100078[], data_0210007c[];
#define ERROR { func_0205ffd4((int *)pp, 1, (int)data_02100000); func_020585d4((Owner **)pp, 3, 1); return 3; }
#define NOMEM { func_0205ffc0(pp, data_0210003c); return 1; }
#define FIND(s, k) ((char *)func_020ab0c4((unsigned char *)(s), (const unsigned char *)(k)))
#define SEND(key, p, t) func_02058528((Owner **)pp, key, (int)(p), 0, t)

int func_02056d1c(registry_t **pp, char *input) {
    int type, id, tag, result;
    Detail *detail;
    registry_t *owner = *pp;
    Entry *entry;

    Pair key1, key101, key100, key2;
    char number[0x10];
    char buf[0x1000];
    char text[0x100];
    if (!func_020602c4(input, data_020fffec, buf, 0x1000)) ERROR
    type = func_020ace00(buf);
    if (!func_020602c4(input, data_02100030, buf, 0x1000)) ERROR
    id = func_020ace00(buf);
    if (func_020602c4(input, data_02100034, buf, 0x1000)) tag = func_020ace00(buf);
    else tag = func_02054b9c(0);
    switch (type) {
    case 1: {
        Msg *m;
        key1 = owner->cb1;
        if (!key1.a) break;
        m = (Msg *)func_020453e8(0xc);
        if (!m) NOMEM
        if (!func_020602c4(input, data_020ffff8, buf, 0x1000)) ERROR
        m->text = func_020453e8(func_020aaddc(buf)+1);
        if (!m->text) NOMEM
        func_020aadf8((char *)m->text, buf);
        m->a = id;
        m->b = tag;
        result = SEND(key1, m, 2);
        if (result) return result;
        break;
    }
    case 2: {
        entry = (Entry *)func_0205d6f8((char **)pp, id);
        char *p;
        BigMsg *m;
        if (!entry) NOMEM
        if (!func_020602c4(input, data_020ffff8, buf, 0x1000)) ERROR
        p = FIND(buf, data_0210004c);
        if (!p) ERROR
        *p = 0;
        if (func_020aaddc(p+8)!=0x20) ERROR
        func_020453b4(entry->token);
        entry->token = 0;
        entry->token = func_020552dc(p+8);
        entry->count++;
        key2 = owner->cb2;
        if (!key2.a) break;
        m = (BigMsg *)func_020453e8(0x40c);
        if (!m) NOMEM
        func_020604b0(m->text, buf, 0x401);
        m->a = id;
        m->b = tag;
        result = SEND(key2, m, 6);
        if (result) return result;
        break;
    }
    case 100: {
        entry = (Entry *)func_0205d6f8((char **)pp, id);
        Msg *m;
        if (!entry) NOMEM
        if (!entry->detail) {
            entry->detail = func_020453e8(0x18);
            if (!entry->detail) NOMEM
            __builtin__clear((unsigned char *)entry->detail, sizeof(Detail));
            ((Detail *)entry->detail)->serial = owner->serial++;
        }
        detail = (Detail *)entry->detail;
        if (!func_020602c4(input, data_020ffff8, buf, 0x1000)) ERROR
        if (!func_020602c4(buf, data_02100058, number, 0x10)) ERROR
        detail->x4 = func_020ace00(number);
        func_020453b4(detail->x8);
        detail->x8 = 0;
        if (!func_020602c4(buf, data_0210005c, text, 0x100)) text[0] = 0;
        detail->x8 = func_020552dc(text);
        if (!detail->x8) NOMEM
        func_020453b4(detail->xc);
        detail->xc = 0;
        if (!func_020602c4(buf, data_02100064, text, 0x100)) text[0] = 0;
        detail->xc = func_020552dc(text);
        if (!detail->xc) NOMEM
        if (!func_020602c4(buf, data_0210006c, number, 0x10)) detail->address = 0;
        else {
            unsigned int a, b, c, d;
            a = func_020ace00(number); b = func_020ace00(number);
            c = func_020ace00(number); d = func_020ace00(number);
            detail->address = ((((c>>24)&0xff)|((d>>8)&0xff00))|((b<<8)&0xff0000))|((a<<24)&0xff000000);
        }
        if (!func_020602c4(buf, data_02100074, number, 0x10)) detail->port = 0;
        else {
            unsigned short a = func_020ace00(number);
            detail->port = (unsigned short)(((a>>8)&0xff)|((a<<8)&0xff00));
        }
        key100 = owner->cb100;
        if (!key100.a) break;
        m = (Msg *)func_020453e8(0xc);
        if (!m) NOMEM
        m->a = id;
        m->text = detail->serial;
        m->b = tag;
        result = SEND(key100, m, 5);
        if (result) return result;
        break;
    }
    case 101: {
        char *p; int value;
        SmallMsg *m;
        if (!func_020602c4(input, data_020ffff8, buf, 0x1000)) ERROR
        p = FIND(buf, data_02100074);
        if (!p) ERROR
        if (!p[3]) ERROR
        value = func_020ace00(p+3);
        p = FIND(buf, data_02100078);
        if (!p) text[0] = 0;
        else func_020604b0(text, p+3, 0x100);
        key101 = owner->cb101;
        if (!key101.a) break;
        m = (SmallMsg *)func_020453e8(0x108);
        if (!m) NOMEM
        m->a = id;
        m->b = value;
        func_020aadf8(m->text, text);
        result = SEND(key101, m, 0);
        if (result) return result;
        break;
    }
    case 102:
        if (!func_020602c4(input, data_020ffff8, buf, 0x1000)) ERROR
        func_02056b38(pp, id, 0x67, (int)data_0210007c);
        break;
    }
    return 0;
}
