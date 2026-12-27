#include <nitro/types.h>
extern char data_02100270[], data_02100284[], data_0210028c[];
extern void GsMem_Free(void *block);
extern int func_02054de0(int a, int b);
extern int Gs_CloseSocket(int socket);
extern int func_0205790c(int *ctx, int sock, char *buf, int *out, int compact, char *name);
extern int Gpi_AppendInt(int *context, char *dst, int a2);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int func_02058818(void *pp, void *e);
extern void func_0205bce4(int *pp, int item);
extern void func_0205ca40(int *self, int *p);
extern int func_0205d4ec(int *pp, void *fn, int z);
typedef struct S {
    char pad0[0x198];
    int v198;
    int v19c;
    int v1a0;
    char pad1[0x30];
    int h1d4;
    int mode;
    int v1dc;
    char pad2[0x0c];
    int v1ec;
    char pad3[4];
    char buf[0x10];
    int h204;
    char pad4[0x424 - 0x208];
    int v424;
    char pad5[0x0c];
    int *v434;
    char pad6[4];
    int v43c;
    int v440;
    char pad7[0x0c];
    int v450;
} S;
void func_02058654(int *self, int flag) {
    S *s = (S *)*self;
    int out[2];
    int *p;
    int t;
    if (s->mode != 4) {
        if (s->mode != 0) {
            if (flag != 0 && s->mode == 3) {
                Gpi_AppendString(self, s->buf, data_02100270);
                Gpi_AppendInt(self, s->buf, s->v198);
                Gpi_AppendString(self, s->buf, data_02100284);
            }
            func_0205790c(self, s->h1d4, s->buf, out, 1, data_0210028c);
            if (s->h1d4 != -1) {
                func_02054de0(s->h1d4, 2);
                Gs_CloseSocket(s->h1d4);
                s->h1d4 = -1;
            }
            if (s->h204 != -1) {
                func_02054de0(s->h204, 2);
                Gs_CloseSocket(s->h204);
                s->h204 = -1;
            }
            s->mode = 4;
            s->v19c = 0;
            s->v1a0 = 0;
        }
        GsMem_Free((void *)s->v1dc);
        s->v1dc = 0;
        GsMem_Free((void *)s->v1ec);
        s->v1ec = 0;
        GsMem_Free(*(void **)s->buf);
        *(int *)s->buf = 0;
        GsMem_Free((void *)s->v440);
        s->v440 = 0;
        GsMem_Free((void *)s->v450);
        s->v450 = 0;
        while ((t = s->v424) != 0) func_0205bce4(self, t);
        s->v424 = 0;
        p = s->v434;
        while (p != 0) {
            int *q = p;
            p = (int *)q[0x3c / 4];
            func_0205ca40(self, q);
        }
        s->v434 = 0;
        while (func_0205d4ec(self, func_02058818, 0) == 0) {}
    }
}
