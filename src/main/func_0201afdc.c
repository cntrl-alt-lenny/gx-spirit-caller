typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct { u32 id:16; u32 rest:16; } Slot;
typedef struct { u64 state, multiplier, increment; } Random;
extern Random data_02102c64;
typedef struct { signed char kind, fields[6]; } CharParam;
typedef struct { short start, end; unsigned char categories[16]; } Schedule;
extern const CharParam data_020b5b80[];
extern const Schedule data_020b6ec4[][96][2];
extern char *GetSystemWork(void);
/* The forwarding thunk returns the integer produced by func_02013998. */
extern int func_020139c4(void);
extern void func_020139d4(void);
extern int func_02018abc(int x);
extern int func_02018f80(void);
extern int func_02018f90(void);
/* Original call supplies no arguments to the four-parameter thunk. */
extern int func_020190c0();
extern int func_020190d0(int x);
extern int func_0201942c(int id);
extern unsigned int func_0201a044(void);
extern unsigned int func_0201a0b8(void);
/* This forwarding helper receives an id in r0 in the original. */
extern int func_0201a110(int id);
extern int func_0201a3ec(void);
extern int func_0201a498(void);
extern int func_0201ada0(int x);
static inline const Schedule *schedule(int level, int id, int mode) {
    return &data_020b6ec4[func_02018abc(level) - 1][id][!func_020190d0(mode)];
}
static inline u32 MATH_Rand32(Random *context, u32 max) {
    context->state = context->multiplier * context->state + context->increment;
    if (max == 0) {
        return (u32)(context->state >> 32);
    } else {
        return (u32)(((context->state >> 32) * max) >> 32);
    }
}
void func_0201afdc(int category, int unused, Slot *out, int *count) {
    Slot candidates[16];
    int n, i, level, mode, id;
    int special, allow3, allow4, score;
    Slot *next;
    int offset, rare;
    u32 r, threshold;
    int amount, j, chosen;
    int min_amount;
    GetSystemWork();
    func_020139d4();
    func_02018abc(func_02018f80());
    level = func_02018f80();
    offset = func_020139c4();
    r = MATH_Rand32(&data_02102c64, 4);
    threshold = MATH_Rand32(&data_02102c64, 101);
    special = r * (func_0201a044() > threshold);
    rare = special != 0;
    if (rare) {
        threshold = MATH_Rand32(&data_02102c64, 101);
        rare = func_0201a0b8() > threshold;
    }
    if (!rare) rare = 0;
    else rare = special - 1;
    n = 0;
    mode = func_020190c0();
    allow3 = func_0201a3ec();
    allow4 = func_0201a498();
    next = candidates;
    *count = 0;
    for (i = 0; i < 95; i++) {
        id = i + 1;
        score = func_02018f90();
        score += func_02018f80() * 100;
        if (data_020b5b80[id].kind == -1) continue;
        if (score < schedule(level, i + 1, mode)->start) continue;
        if (score > schedule(level, i + 1, mode)->end) continue;
        if (category != schedule(level, i + 1, mode)->categories[offset]) continue;
        if (id == 47) {
            if (rare) { } else continue;
        } else if (func_0201942c(id)) {
            if (special == 0) continue;
            if (!func_0201a110(id)) { } else continue;
        } else {
            switch (data_020b5b80[id].kind) {
            case 3: if (allow3) break; continue;
            case 4: if (allow4 == 0) continue; break;
            }
        }
        n++;
        next->id = id;
        next++;
    }
    func_0201ada0(category);
    min_amount = 1;
    amount = min_amount + MATH_Rand32(&data_02102c64, func_0201ada0(category) - min_amount + 1);
    if (n == 0) *count = 0;
    if (category > 16) amount = 1;
    if (n <= amount) {
        for (j = 0; j < n; j++) {
            out[*count].id = candidates[j].id;
            (*count)++;
        }
    } else {
        for (j = 0; j < amount; j++) {
            chosen = MATH_Rand32(&data_02102c64, n);
            out[*count].id = candidates[chosen].id;
            (*count)++;
            for (; chosen < n - 1; chosen++) candidates[chosen] = candidates[chosen+1];
            n--;
        }
    }
}
