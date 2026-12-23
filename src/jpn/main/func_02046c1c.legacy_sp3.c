typedef void (*Handler)(int, int, int, int, int, int);
typedef struct {
    char pad0[0x1c];
    void *store;
    int unknown;
    int state;
    char pad28[0x60];
    Handler handler;
    int handler_arg;
} Context;
typedef struct {
    int id;
    int type;
    char text[0x100];
    char other[0x100];
    int x;
    int y;
} Entry;
extern Context *data_0219da0c;
extern char data_020ff838[], data_020ff83c[], data_020ff828[];
extern int func_02045230(void);
extern void func_02046788(void);
extern void func_0204664c(int arg);
extern int func_02049118(int a);
/* This caller supplies an extra r1 argument beyond the existing C definition. */
extern int func_02055654(void *self, int id);
extern int func_020556c4(void **a0, int a1, int *out);
extern int func_02055744(void *a0, int id, Entry *out);
extern int func_02045a74(char *key, char *out, char *text, int sep);
extern long func_020acbac(char *s, char **end, int base);
extern void func_020511a8(int a0, int a1, int a2, int a3, int a4);
extern void func_020461ac(int a, int b, int c, int d, int e);
extern void func_0204520c(int a0, int a1);
extern int func_02048fc4(int id, char *a, char *b);
int func_02046c1c(int a0, Handler a1, int a2, int a3, int a4) {
    int index = -1;
    char number[4];
    Entry entry;
    int id;
    unsigned char first; unsigned char second;
    if (func_02045230() != 0 || data_0219da0c->state != 3) return 0;
    func_02046788();
    data_0219da0c->handler = a1;
    data_0219da0c->handler_arg = a2;
    func_0204664c(5);
    id = func_02049118(a0);
    if (id == 0 || func_02055654(&data_0219da0c->store, id) == 0) {
        a3 = 11;
    } else {
        func_020556c4(&data_0219da0c->store, id, &index);
        func_02055744(&data_0219da0c->store, index, &entry);
        if (entry.type != 6) {
            a3 = 11;
        } else {
            number[0] = '0';
            func_02045a74(data_020ff838, number, entry.text, 47);
            first = func_020acbac(number, 0, 10);
            func_02045a74(data_020ff83c, number, entry.text, 47);
            second = func_020acbac(number, 0, 10);
            if (second == first) {
                a3 = 13;
            } else {
                func_020511a8(id, (int)func_020461ac, 0, a3, a4);
                return 1;
            }
        }
    }
    func_0204520c(a3, 0);
    data_0219da0c->handler(a3, 0, 1, 0, 0, data_0219da0c->handler_arg);
    if (data_0219da0c != 0 && data_0219da0c->state == 5) {
        func_0204664c(3);
        func_02048fc4(1, data_020ff828, 0);
    }
    return 1;
}


