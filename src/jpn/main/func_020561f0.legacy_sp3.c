typedef struct { signed char *data; int unk4; int size; int used; } SendBuffer;
typedef struct { unsigned char *data; int size; int used; } RecvBuffer;
typedef struct Session { char pad[0x1d4]; int sock, state; RecvBuffer recv; int unk1e8; unsigned char *line; int capacity; SendBuffer send; } Session;
typedef struct Owner Owner;
typedef struct Root2 Root2;
typedef struct Node2 Node2;
extern void *func_0204537c(void *p, int size);
extern void func_020552b0(void *p);
extern int func_02056ca8(int *ctx, unsigned char *line);
extern int func_0205790c(void *ctx, int sock, SendBuffer *buf, int *out, int compact, char *name);
extern int func_02057a8c(int *ctx, int sock, RecvBuffer *buf, int *out, int *done, char *name);
extern void func_02058560(void *ctx, int a, int b);
extern int func_0205ae58(Session **pp, void *out);
extern int func_0205bbb0(int *ctx, Node2 *node, unsigned char *line);
extern int func_0205bc58(Owner **pp);
extern int func_0205bc98(Root2 **pp, Node2 **out, int key);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0205ff60(int *a0, int a1, int a2);
extern int func_02060358(char **ctx, char *line, int check);
extern void func_02060430(int a, ...);
extern void *func_020a7274(void *dst, signed char *src, int count);
extern signed char *func_020a7294(signed char *dst, signed char *src, int n);
extern int func_020aaf60(unsigned char *s1, unsigned char *s2, int n);
extern unsigned char *func_020aafd0(unsigned char *haystack, const unsigned char *needle);
extern int func_020acd0c(const char *s);
extern char data_020ffd74[], data_020ffd78[];
extern unsigned char data_020ffda4[], data_020ffdac[], data_020ffdc8[], data_020ffdd0[], data_020ffdf8[], data_020ffe00[], data_020ffe08[], data_020ffe38[];
extern char data_020ffdb8[];
int func_020561f0(int *ctx) {
    Node2 *node;
    int length;
    int done = 0;
    Session *s = *(Session **)ctx;
    int result;
    unsigned char *p;
    do {
        func_0205ae58((Session **)ctx, &s->send);
        result = func_0205790c(ctx, s->sock, &s->send, &done, 1, data_020ffd74);
        if (result != 0) return result;
        result = func_02057a8c(ctx, s->sock, &s->recv, &length, &done, data_020ffd74);
        if (result != 0) {
            if (result != 3) return result;
            func_0205ff60(ctx, 5, (int)data_020ffd78);
            func_02058560(ctx, 3, 1);
            return 3;
        }
        while ((p = func_020aafd0(s->recv.data, data_020ffda4)) != 0) {
            *p = 0;
            func_02060430((int)ctx, data_020ffdac, s->recv.data);
            length = p - s->recv.data;
            if (length > s->capacity) {
                int growth = length;
                unsigned char *newbuf;
                if (growth < 0x800) growth = 0x800;
                s->capacity += growth;
                newbuf = func_0204537c(s->line, s->capacity + 1);
                if (newbuf == 0) {
                    func_0205ff4c(ctx, data_020ffdb8);
                    return 1;
                }
                s->line = newbuf;
            }
            func_020a7274(s->line, (signed char *)s->recv.data, length + 1);
            s->recv.used -= (p + 7) - s->recv.data;
            func_020a7294((signed char *)s->recv.data, (signed char *)(p + 7), s->recv.used + 1);
            p = s->line;
            {
                unsigned char *q = func_020aafd0(p, data_020ffdc8);
                if (q != 0) {
                    int key = func_020acd0c((char *)q + 4);
                    if (func_0205bc98((Root2 **)ctx, &node, key) == 0) {
                        func_02060430((int)ctx, data_020ffdd0, key);
                    } else {
                        result = func_0205bbb0(ctx, node, s->line);
                        if (result != 0) return result;
                    }
                } else {
                    if (func_02060358((char **)ctx, (char *)p, 1) != 0) return 4;
                    p = s->line;
                    if (func_020aaf60(p, data_020ffdf8, 4) == 0) {
                        result = func_02056ca8(ctx, p);
                        if (result != 0) return result;
                    } else if (func_020aaf60(p, data_020ffe00, 10) != 0) {
                        func_02060430((int)ctx, data_020ffe08);
                    }
                }
            }
        }
        if (done != 0) {
            s->state = 4;
            func_0205ff60(ctx, 7, (int)data_020ffe38);
            func_02058560(ctx, 3, 1);
            return 0;
        }
        result = func_0205bc58((Owner **)ctx);
        if (result != 0) func_020552b0((void *)10);
    } while (result != 0);
    return 0;
}

