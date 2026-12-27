typedef struct {
    char pad[0x68];
    char *base;
    char pad6c[7];
    signed char state;
} Obj;

extern int SOCLi_AllocWriteBuffer(void *socket, int requested, int maximum, int *offset, int flags);
extern int SOCLi_ExecWriteCommand(Obj *a, char *buf, int len, int off, unsigned short port,
    int addr, int flags);

int SOCLi_WriteBuffer(Obj *a, char *b, int c, unsigned short d, int e, int f) {
    char *base = a->base;
    char *inner = *(char **)(base + 0x10c);
    int length = *(int *)(inner + 0x48);
    int count;
    int total = 0;
    int limit;
    int offset;

    if (a->state == 1) {
        if (c > length - 0x2a) {
            return -0x23;
        }
        limit = c;
    } else {
        limit = length - 0x36;
        if (c <= limit) {
            limit = c;
        }
    }
    while (c > 0) {
        count = SOCLi_AllocWriteBuffer(a, c, limit, &offset, f);
        if (count > 0) {
            if (SOCLi_ExecWriteCommand(a, b, count, offset, d, e, f) <= 0) {
                return -6;
            }
            b += count;
            c -= count;
            total += count;
        }
        if (!(f & 1)) {
            if (count > 0) {
                break;
            }
            return -6;
        }
    }
    return total;
}
