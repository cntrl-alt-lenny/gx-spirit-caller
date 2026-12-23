/* func_02009ab0: fill pack n's 2-bit rarity slots. Every block of ten slots
 * draws from a fresh set of weights, and so does the remainder. */
typedef struct {
    unsigned char unk;
    unsigned char count;
    unsigned short pad;
    unsigned int words[4];
    char rest[8];
} Entry;
typedef struct { char pad[0x38]; void *seed; } Seed;
typedef struct { char pad[0xa74]; unsigned int flags; } Mode;
typedef struct { char pad[0xf8]; unsigned short level; } Level;

extern Entry data_021064b8[];
extern Seed data_021040ac;
extern Mode data_02104f3c;
extern Level data_0210593c;
extern void func_020a9950(void *p);
extern int func_020a991c(void);

static inline void init_weights(int *weights) {
    unsigned int mode = data_02104f3c.flags;

    weights[0] = 7;
    weights[1] = 2;
    weights[2] = 1;
    mode = (mode & 0x1f00000) >> 20;
    if (mode == 14) {
        switch (data_0210593c.level) {
        case 0:
            weights[0] = 6;
            weights[1] = 3;
            weights[2] = 1;
            break;
        case 1:
            weights[0] = 6;
            weights[1] = 2;
            weights[2] = 2;
            break;
        case 2:
            weights[0] = 5;
            weights[1] = 3;
            weights[2] = 2;
            break;
        }
    }
}

void func_02009ab0(int n) {
    Entry *e;
    int total, block, j, done, remain;
    int weights[3];
    int index, pos;

    if (n == 0) return;
    func_020a9950(data_021040ac.seed);
    e = &data_021064b8[n - 1];
    pos = 0;
    e->words[3] = 0;
    e->words[2] = 0;
    e->words[1] = 0;
    e->words[0] = 0;
    total = e->count / 10;
    for (block = 0; block < total; block++) {
        init_weights(weights);
        for (j = 0; j < 10; j++) {
            done = 0;
            while (!done) {
                index = func_020a991c() % 3;
                if (weights[index] > 0) {
                    e->words[pos / 16] |= (index + 1) << ((pos % 16) * 2);
                    weights[index]--;
                    done = 1;
                }
            }
            pos++;
        }
    }
    remain = e->count - total * 10;
    init_weights(weights);
    for (j = 0; j < remain; j++) {
        done = 0;
        while (!done) {
            index = func_020a991c() % 3;
            if (weights[index] > 0) {
                e->words[pos / 16] |= (index + 1) << ((pos % 16) * 2);
                weights[index]--;
                done = 1;
            }
        }
        pos++;
    }
}
