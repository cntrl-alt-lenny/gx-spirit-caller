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

extern state_t data_ov000_021c7bac;
extern history_t data_02103fcc;
extern char *GetSystemWork(void);
/* Both wrappers are defined as void but this caller uses their r0 results. */
extern int func_02013980(void);
extern int func_02013990(void);
extern int func_0203737c(int a, int b, int c, int d);

void func_ov000_021b2760(void) {
    state_t *state = &data_ov000_021c7bac;
    int id = func_02013980() + 15;

    if (((system_t *)GetSystemWork())->id && !state->mode)
        id = ((system_t *)GetSystemWork())->id;
    else if (func_02013990() == 15)
        id = 18;

    data_02103fcc.previous = data_02103fcc.current;
    data_02103fcc.current = id;
    func_0203737c(id, 1, 0, -1);
}
