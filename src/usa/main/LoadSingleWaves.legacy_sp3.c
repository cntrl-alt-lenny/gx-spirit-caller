typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Pair {
    int a;
    int b;
} Pair;

typedef struct Rec {
    u8 type;
    u8 pad1;
    u16 h2;
    u16 h4;
    char pad6[10];
} Rec;

extern void func_02095f4c(Pair *p, void *);
extern int SND_GetNextInstData(void *base, Rec *out, Pair *state);
extern int LoadSingleWave(void *a, int b, int c, int d);

int LoadSingleWaves(void *a, void *q, int key, int c, int d) {
    Pair t;
    Pair p8;
    Rec r;

    func_02095f4c(&p8, q);
    t = p8;
    if (q == 0) {
        return 0;
    }
    if (SND_GetNextInstData(q, &r, &t) != 0) {
        do {
            if (r.type == 1 && key == r.h4) {
                if (LoadSingleWave(a, r.h2, c, d) == 0) {
                    return 0;
                }
            }
        } while (SND_GetNextInstData(q, &r, &t) != 0);
    }
    return 1;
}
