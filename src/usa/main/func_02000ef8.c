typedef struct {
    char pad[0xb64];
    int state;
    int flag;
} State_02000ef8;

extern State_02000ef8 data_02103fcc;
extern char data_02102b80[];
extern int func_02000d4c(void);
extern int func_02000c4c(int idx);
extern void func_02001520(void);
extern void func_020057c0(void *fn);

int func_02000ef8(void) {
    State_02000ef8 *s = &data_02103fcc;
    switch (s->state) {
    case 0x16:
    case 0x1c:
    case 0x20:
    case 0x34:
    case 0x36:
        s->state = func_02000d4c();
        *(int *)data_02102b80 = func_02000c4c(s->state);
        func_020057c0(func_02001520);
        s->flag = 0;
        return 1;
    }
    return 0;
}
