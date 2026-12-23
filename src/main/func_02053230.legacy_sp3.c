extern void func_02093b00(unsigned int *buf);
typedef struct {
    unsigned long long a;
    unsigned long long b;
    int useFirst;
} Ids;
typedef struct {
    int flags;
    int idLow;
} Node;
extern void func_02044c60(Ids *ids);
extern void func_020536d0(Node *node, unsigned long long id);
extern void func_020536c8(void *self, int hi);
extern void func_02053600(void *self, int flag);

void func_02053230(void *self) {
    Ids ids;
    unsigned int buf[8];
    unsigned int i;
    unsigned long long seed;
    unsigned long long result;

    func_02093b00(buf);
    for (i = 1; i < 8; i++) {
        buf[i] ^= *(&buf[i] - 1);
    }
    seed = buf[7];

    func_02044c60(&ids);
    if (ids.useFirst != 0) {
        func_020536d0(self, ids.a);
    } else {
        func_020536d0(self, ids.b);
    }

    result = seed * 0x5d588b656c078965ULL + 0x269ec3ULL;
    func_020536c8(self, (int)(result >> 32));
    func_02053600(self, 1);
}
