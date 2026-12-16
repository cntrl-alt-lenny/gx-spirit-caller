typedef struct {
    char pad[0x8e8];
    unsigned low : 11;
    unsigned id : 8;
    unsigned rest : 13;
} system_t;

typedef struct {
    char pad[0x1f84];
    unsigned mode : 4;
    unsigned rest : 28;
} state_t;

typedef struct {
    char pad[0xb7c];
    int current;
    int previous;
} history_t;

extern state_t data_ov000_021c7c8c;
extern history_t data_021040ac;
extern char *GetSystemWork(void);
/* Both wrappers are defined as void but this caller uses their r0 results. */
extern int func_020139b4(void);
extern int func_020139c4(void);
extern int func_020373cc(int a, int b, int c, int d);

void func_ov000_021b284c(void) {
    state_t *state = &data_ov000_021c7c8c;
    int id = func_020139b4() + 15;

    if (((system_t *)GetSystemWork())->id && !state->mode)
        id = ((system_t *)GetSystemWork())->id;
    else if (func_020139c4() == 15)
        id = 18;

    data_021040ac.previous = data_021040ac.current;
    data_021040ac.current = id;
    func_020373cc(id, 1, 0, -1);
}
