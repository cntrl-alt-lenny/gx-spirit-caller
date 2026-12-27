#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

typedef struct { int a, b; } Pair;
typedef struct registry_t { char pad[0x1ac]; Pair cb2, cb100, cb1, cb101; char pad2[0x264]; int serial; } registry_t;
typedef struct { int serial, x4; char *x8, *xc; unsigned int address; int port; } Detail;
typedef struct { int key, x4; Detail *detail; int xc; char *token; int count, x18; } Entry;
typedef struct { int a, b; char *text; } Msg;
typedef struct { int a, b; int serial; } SerialMsg;
typedef struct { int a, b; char text[0x404]; } BigMsg;
typedef struct { int a, b; char text[0x100]; } SmallMsg;
typedef struct Owner Owner;
typedef struct Src Src;
extern void *GsMem_Alloc(int size);
extern void GsMem_Free(void *block);
extern int Gs_GetSeconds(int *out);
extern char *Gs_DuplicateString(void *self);
extern int func_02056ac4(registry_t **pp, int key, int a2, char *text);
extern int Gpi_QueueCallback(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void Gpi_QueueError(Owner **context, int arg, int kind);
extern void *func_0205d684(char **pp, int key);
extern void Gpi_SetErrorString(void *context, char *message);
extern void Gpi_SetError(int *context, int error, int message);
extern int Gpi_CopyCommandValue(char *line, char *key, char *out, int size);
extern void Gpi_CopyString(char *dst, char *src, int capacity);
extern int func_020aace8(const char *s);

extern char data_020fff0c[], data_020fff18[], data_020fff20[], data_020fff50[], data_020fff54[], data_020fff5c[], data_020fff6c[], data_020fff78[], data_020fff7c[], data_020fff84[], data_020fff8c[], data_020fff94[], data_020fff98[], data_020fff9c[];
#define ERROR { Gpi_SetError((int *)pp, 1, (int)data_020fff20); Gpi_QueueError((Owner **)pp, 3, 1); return 3; }
#define NOMEM { Gpi_SetErrorString(pp, data_020fff5c); return 1; }
#define FIND(s, k) ((char *)strstr((unsigned char *)(s), (const unsigned char *)(k)))
#define SEND(key, p, t) Gpi_QueueCallback((Owner **)pp, key, (int)(p), 0, t)

int Gpi_HandleBuddyMessage(registry_t **pp, char *input) {
    int type, id, tag, result;
    Detail *detail;
    registry_t *owner = *pp;
    Entry *entry;

    Pair key1, key101, key100, key2;
    char number[0x10];
    char buf[0x1000];
    char text[0x100];
    if (!Gpi_CopyCommandValue(input, data_020fff0c, buf, 0x1000)) ERROR
    type = atol(buf);
    if (!Gpi_CopyCommandValue(input, data_020fff50, buf, 0x1000)) ERROR
    id = atol(buf);
    if (Gpi_CopyCommandValue(input, data_020fff54, buf, 0x1000)) tag = atol(buf);
    else tag = Gs_GetSeconds(0);
    switch (type) {
    case 1: {
        Msg *m;
        key1 = owner->cb1;
        if (!key1.a) break;
        m = (Msg *)GsMem_Alloc(0xc);
        if (!m) NOMEM
        if (!Gpi_CopyCommandValue(input, data_020fff18, buf, 0x1000)) ERROR
        m->text = GsMem_Alloc(func_020aace8(buf)+1);
        if (!m->text) NOMEM
        strcpy(m->text, buf);
        m->a = id;
        m->b = tag;
        result = SEND(key1, m, 2);
        if (result) return result;
        break;
    }
    case 2: {
        entry = func_0205d684((char **)pp, id);
        char *p;
        BigMsg *m;
        if (!entry) NOMEM
        if (!Gpi_CopyCommandValue(input, data_020fff18, buf, 0x1000)) ERROR
        p = FIND(buf, data_020fff6c);
        if (!p) ERROR
        *p = 0;
        if (func_020aace8(p+8)!=0x20) ERROR
        GsMem_Free(entry->token);
        entry->token = 0;
        entry->token = Gs_DuplicateString(p+8);
        entry->count++;
        key2 = owner->cb2;
        if (!key2.a) break;
        m = (BigMsg *)GsMem_Alloc(0x40c);
        if (!m) NOMEM
        Gpi_CopyString(m->text, buf, 0x401);
        m->a = id;
        m->b = tag;
        result = SEND(key2, m, 6);
        if (result) return result;
        break;
    }
    case 100: {
        entry = func_0205d684((char **)pp, id);
        SerialMsg *m;
        if (!entry) NOMEM
        if (!entry->detail) {
            entry->detail = GsMem_Alloc(0x18);
            if (!entry->detail) NOMEM
            __builtin__clear((unsigned char *)entry->detail, sizeof(Detail));
            entry->detail->serial = owner->serial++;
        }
        detail = entry->detail;
        if (!Gpi_CopyCommandValue(input, data_020fff18, buf, 0x1000)) ERROR
        if (!Gpi_CopyCommandValue(buf, data_020fff78, number, 0x10)) ERROR
        detail->x4 = atol(number);
        GsMem_Free(detail->x8);
        detail->x8 = 0;
        if (!Gpi_CopyCommandValue(buf, data_020fff7c, text, 0x100)) text[0] = 0;
        detail->x8 = Gs_DuplicateString(text);
        if (!detail->x8) NOMEM
        GsMem_Free(detail->xc);
        detail->xc = 0;
        if (!Gpi_CopyCommandValue(buf, data_020fff84, text, 0x100)) text[0] = 0;
        detail->xc = Gs_DuplicateString(text);
        if (!detail->xc) NOMEM
        if (!Gpi_CopyCommandValue(buf, data_020fff8c, number, 0x10)) detail->address = 0;
        else {
            unsigned int a, b, c, d;
            a = atol(number); b = atol(number);
            c = atol(number); d = atol(number);
            detail->address = ((((c>>24)&0xff)|((d>>8)&0xff00))|((b<<8)&0xff0000))|((a<<24)&0xff000000);
        }
        if (!Gpi_CopyCommandValue(buf, data_020fff94, number, 0x10)) detail->port = 0;
        else {
            unsigned short a = atol(number);
            detail->port = (unsigned short)(((a>>8)&0xff)|((a<<8)&0xff00));
        }
        key100 = owner->cb100;
        if (!key100.a) break;
        m = (SerialMsg *)GsMem_Alloc(0xc);
        if (!m) NOMEM
        m->a = id;
        m->serial = detail->serial;
        m->b = tag;
        result = SEND(key100, m, 5);
        if (result) return result;
        break;
    }
    case 101: {
        char *p; int value;
        SmallMsg *m;
        if (!Gpi_CopyCommandValue(input, data_020fff18, buf, 0x1000)) ERROR
        p = FIND(buf, data_020fff94);
        if (!p) ERROR
        if (!p[3]) ERROR
        value = atol(p+3);
        p = FIND(buf, data_020fff98);
        if (!p) text[0] = 0;
        else Gpi_CopyString(text, p+3, 0x100);
        key101 = owner->cb101;
        if (!key101.a) break;
        m = (SmallMsg *)GsMem_Alloc(0x108);
        if (!m) NOMEM
        m->a = id;
        m->b = value;
        strcpy(m->text, text);
        result = SEND(key101, m, 0);
        if (result) return result;
        break;
    }
    case 102:
        if (!Gpi_CopyCommandValue(input, data_020fff18, buf, 0x1000)) ERROR
        func_02056ac4(pp, id, 0x67, data_020fff9c);
        break;
    }
    return 0;
}
