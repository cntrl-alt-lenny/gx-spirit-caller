typedef unsigned long long u64;
typedef unsigned int u32;
typedef struct { u32 id:16; u32 rest:16; } Slot;
typedef struct { u64 state, multiplier, increment; } Random;
extern Random data_02102b84;
typedef struct { signed char kind, fields[6]; } CharParam;
typedef struct { short start, end; unsigned char categories[16]; } Schedule;
extern const CharParam data_020b5a8c[];
extern const Schedule data_020b6dd0[][96][2];
extern char *GetSystemWork(void);
/* The forwarding thunk returns the integer produced by func_02013964. */
extern int func_02013990(void);
extern void func_020139a0(void);
extern int func_02018a88(int x);
extern int func_02018f4c(void);
extern int func_02018f5c(void);
/* Original call supplies no arguments to the four-parameter thunk. */
extern int func_0201908c();
extern int func_0201909c(int x);
extern int func_020193f8(int id);
extern unsigned int func_0201a010(void);
extern unsigned int func_0201a084(void);
/* This forwarding helper receives an id in r0 in the original. */
extern int func_0201a0dc(int id);
extern int func_0201a3b8(void);
extern int func_0201a464(void);
extern int func_0201ad60(int x);
static inline const Schedule *schedule(int level, int id, int mode) {
    return &data_020b6dd0[func_02018a88(level) - 1][id][!func_0201909c(mode)];
}
static inline u32 MATH_Rand32(Random *context, u32 max) {
    context->state = context->multiplier * context->state + context->increment;
    if (max == 0) {
        return (u32)(context->state >> 32);
    } else {
        return (u32)(((context->state >> 32) * max) >> 32);
    }
}
void func_0201af9c(int category, int unused, Slot *out, int *count) {
    Slot candidates[16];
    int n, i, level, mode, id;
    int special, allow3, allow4, score;
    Slot *next;
    int offset, rare;
    u32 r, threshold;
    int amount, j, chosen;
    int min_amount;
    GetSystemWork();
    func_020139a0();
    func_02018a88(func_02018f4c());
    level = func_02018f4c();
    offset = func_02013990();
    r = MATH_Rand32(&data_02102b84, 4);
    threshold = MATH_Rand32(&data_02102b84, 101);
    special = r * (func_0201a010() > threshold);
    rare = special != 0;
    if (rare) {
        threshold = MATH_Rand32(&data_02102b84, 101);
        rare = func_0201a084() > threshold;
    }
    if (!rare) rare = 0;
    else rare = special - 1;
    n = 0;
    mode = func_0201908c();
    allow3 = func_0201a3b8();
    allow4 = func_0201a464();
    next = candidates;
    *count = 0;
    for (i = 0; i < 95; i++) {
        id = i + 1;
        score = func_02018f5c();
        score += func_02018f4c() * 100;
        if (data_020b5a8c[id].kind == -1) continue;
        if (score < schedule(level, i + 1, mode)->start) continue;
        if (score > schedule(level, i + 1, mode)->end) continue;
        if (category != schedule(level, i + 1, mode)->categories[offset]) continue;
        if (id == 47) {
            if (rare) { } else continue;
        } else if (func_020193f8(id)) {
            if (special == 0) continue;
            if (!func_0201a0dc(id)) { } else continue;
        } else {
            switch (data_020b5a8c[id].kind) {
            case 3: if (allow3) break; continue;
            case 4: if (allow4 == 0) continue; break;
            }
        }
        n++;
        next->id = id;
        next++;
    }
    func_0201ad60(category);
    min_amount = 1;
    amount = min_amount + MATH_Rand32(&data_02102b84, func_0201ad60(category) - min_amount + 1);
    if (n == 0) *count = 0;
    if (category > 16) amount = 1;
    if (n <= amount) {
        for (j = 0; j < n; j++) {
            out[*count].id = candidates[j].id;
            (*count)++;
        }
    } else {
        for (j = 0; j < amount; j++) {
            chosen = MATH_Rand32(&data_02102b84, n);
            out[*count].id = candidates[chosen].id;
            (*count)++;
            for (; chosen < n - 1; chosen++) candidates[chosen] = candidates[chosen+1];
            n--;
        }
    }
}
