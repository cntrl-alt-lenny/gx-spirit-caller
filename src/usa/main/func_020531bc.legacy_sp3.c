extern void func_02093a0c(unsigned int *buf);
typedef struct {
    unsigned long long a;
    unsigned long long b;
    int useFirst;
} Ids;
typedef struct {
    int flags;
    int idLow;
} Node;
extern void func_02044c10(Ids *ids);
extern void func_0205365c(Node *node, unsigned long long id);
extern void func_02053654(void *self, int hi);
extern void func_0205358c(void *self, int flag);

void func_020531bc(void *self) {
    Ids ids;
    unsigned int buf[8];
    unsigned int i;
    unsigned long long seed;
    unsigned long long result;

    func_02093a0c(buf);
    for (i = 1; i < 8; i++) {
        buf[i] ^= *(&buf[i] - 1);
    }
    seed = buf[7];

    func_02044c10(&ids);
    if (ids.useFirst != 0) {
        func_0205365c(self, ids.a);
    } else {
        func_0205365c(self, ids.b);
    }

    result = seed * 0x5d588b656c078965ULL + 0x269ec3ULL;
    func_02053654(self, (int)(result >> 32));
    func_0205358c(self, 1);
}
