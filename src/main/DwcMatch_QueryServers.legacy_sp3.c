/* DwcMatch_QueryServers: ask the server list for hosts: the keys wanted, a filter for the current kind of
 * match, and the request itself.
 *
 * type, players and pid are volatile. For type there is evidence elsewhere: it is the byte at 0x369
 * in func_02045d0c and func_02046094, and the original loads it twice in a row at eight places in
 * six functions. For players and pid it is an open guess that rests only on the order of the loads
 * for func_0204f040: without volatile on either one, two or three words differ. */
typedef struct Match {
    char pad0[0x15];
    volatile unsigned char type;
    volatile unsigned char players;
    char pad17[0xcd];
    char *query;
    char pade8[0xb8];
    int state;
    char pad1a4[0x5c];
    volatile int pid;
    int target;
    int reserved;
} Match;
struct Key { unsigned char id; char pad1[11]; };

extern Match *DwcMatch_GetWork(void);
extern int func_0204f040(char *buf, int pid, int players, int type);
extern void func_02068cd8(char *p);
extern int func_02068df0(char *self, int async, int value, unsigned char *items, int count,
                         const char *text, int arg);
extern int OS_SNPrintf(signed char *buffer, int bufsz, const signed char *format, ...);
extern char data_020ff980[];
extern char data_020ffa44[];
extern char data_020ffa50[];
extern int data_0219dc90;
extern struct Key data_0219dcb4[];

int DwcMatch_QueryServers(int arg) {
    char buf[0x100];
    unsigned char list[0xa1];
    int n;
    int i;
    int tmp;
    int r;
    struct Key *src;
    unsigned char *out;

    list[0] = 8;
    list[1] = 10;
    list[2] = 0x32;
    list[3] = 0x33;
    list[4] = 0x34;
    list[5] = 0x35;
    list[6] = 0x36;
    n = 7;
    if (DwcMatch_GetWork()->type == 0 || DwcMatch_GetWork()->type == 1) {
        out = list + 7;
        src = data_0219dcb4;
        for (i = 0; i < 0x9a; i++) {
            if (src->id != 0) {
                *out++ = src->id;
                n++;
            }
            src++;
        }
    }
    switch (DwcMatch_GetWork()->state) {
    case 3:
        if (DwcMatch_GetWork()->reserved == 0) {
            func_0204f040(buf, DwcMatch_GetWork()->pid, DwcMatch_GetWork()->players,
                          DwcMatch_GetWork()->type);
            tmp = data_0219dc90;
            if (tmp != 0) {
                OS_SNPrintf((signed char *)buf, 0x100, (const signed char *)data_020ffa44, buf,
                            tmp);
            }
            break;
        }
        arg = DwcMatch_GetWork()->reserved;
    case 2:
    case 4:
    case 5:
        OS_SNPrintf((signed char *)buf, 0x100, (const signed char *)data_020ffa50, data_020ff980,
                    arg);
        DwcMatch_GetWork()->target = arg;
        break;
    }
    func_02068cd8(DwcMatch_GetWork()->query);
    for (i = 0; i < 5; i++) {
        r = func_02068df0(DwcMatch_GetWork()->query, 1, 0, list, n, buf, 6);
        if (r == 0) return r;
        if (r != 2) return r;
    }
    return r;
}
