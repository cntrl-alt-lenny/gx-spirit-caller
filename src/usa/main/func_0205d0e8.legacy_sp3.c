typedef struct Node {
    int state;
    char _pad4[0x4];
    int x8;
    int xc;
    char _pad10[0x4];
    int x14;
    char *name;
    char _pad1c[0x4];
    int x20;
    char _pad24[0x4];
    char buf[0x8];
    int len;
    char _pad34[0x8];
    struct Node *next;
} Node;

typedef struct {
    char _pad0[0x18];
    char *x18;
} Conn;

typedef struct {
    char _pad0[0x110];
    char x110[0x90];
    int x1a0;
    char _pad1a4[0x290];
    Node *head;
} Ctx;

extern char data_02100ae8[], data_02100c18[], data_02100c20[], data_02100c28[];
extern char data_02100c30[], data_02100c10[], data_02100bd8[], data_02100c40[];
extern char data_02100c50[], data_02100c48[], data_02100c74[], data_02100b88[], data_02100a84[];

extern int func_0205c4d8(void *pp, Node *req);
extern int func_0206015c(void *ctx, int sock, int *status);
extern void Gpi_SetErrorString(void *context, char *message);
extern int func_0205d648(void *pp, int val, Conn **out);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int v);
extern void GsMem_Free(char *block);
extern int func_0205d44c(Conn *self);
extern int func_0205d600(void *pp, Conn *c);
extern int func_02057a8c(void *ctx, int sock, char **buf, int *out, int *done, char *name);
extern int func_0205790c(void *ctx, int sock, void *buf, int *out, int compact, char *name);
extern int func_0205c670(void *pp, Node *req);
extern char *strstr(char *haystack, char *needle);
extern int strncmp(char *left, char *right, int count);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

int func_0205d0e8(void **pp, Node *node) {
    Ctx *ctx = (Ctx *)*pp;
    int a, b, c;
    Conn *conn;
    int r;
    char *p;
    char *name;
    Node *n;
    int keep;

    switch (node->state) {
    case 0x65:
        break;
    case 0x66:
        r = func_0205c4d8(pp, node);
        if (r != 0) {
            return r;
        }
        break;
    case 0x67:
        r = func_0206015c(pp, node->x8, &a);
        if (r != 0) {
            return r;
        }
        if (a == 4) {
            Gpi_SetErrorString(pp, data_02100ae8);
            return 3;
        }
        if (a == 3) {
            keep = 1;
            if (func_0205d648(pp, node->xc, &conn) == 0) {
                Gpi_SetErrorString(pp, data_02100ae8);
                return 3;
            }
            Gpi_AppendString(pp, node->buf, data_02100c18);
            Gpi_AppendString(pp, node->buf, data_02100c20);
            Gpi_AppendInt(pp, node->buf, ctx->x1a0);
            Gpi_AppendString(pp, node->buf, data_02100c28);
            Gpi_AppendString(pp, node->buf, ctx->x110);
            Gpi_AppendString(pp, node->buf, data_02100c30);
            Gpi_AppendString(pp, node->buf, conn->x18);
            Gpi_AppendString(pp, node->buf, data_02100c10);
            for (n = ctx->head; n != 0; n = n->next) {
                if (n->xc == node->xc && n != node && n->state <= 0x67) {
                    keep = 0;
                }
            }
            if (keep != 0) {
                GsMem_Free(conn->x18);
                conn->x18 = 0;
                if (func_0205d44c(conn) != 0) {
                    func_0205d600(pp, conn);
                }
            }
            node->state = 0x68;
        }
        break;
    case 0x68:
        r = func_02057a8c(pp, node->x8, &node->name, &b, &c, data_02100bd8);
        if (r != 0) {
            return r;
        }
        p = strstr(node->name, data_02100c10);
        if (p != 0) {
            *p = 0;
            name = node->name;
            if (strncmp(name, data_02100c40, 7) == 0) {
                node->x14 = node->x14 + 1;
                if (node->x14 > 1) {
                    Gpi_SetErrorString(pp, data_02100c50);
                    return 3;
                }
                r = func_0205c670(pp, node);
                if (r != 0) {
                    return r;
                }
            } else if (strncmp(name, data_02100c48, 6) != 0) {
                Gpi_SetErrorString(pp, data_02100c74);
                return 3;
            }
            node->state = 0x69;
            node->x20 = 0;
        }
        break;
    default:
        Assert_Fail(data_02100b88, data_02100a84, 0, 0x9f);
        break;
    }
    if (node->len > 0) {
        r = func_0205790c(pp, node->x8, node->buf, &c, 1, data_02100bd8);
        if (c != 0 || r != 0) {
            node->state = 0x6a;
        }
    }
    return 0;
}
