typedef struct {
    char pad[0xb64];
    int state;
    int flag;
} State_02000ef8;

extern State_02000ef8 gSharedState;
extern char data_02102b80[];
extern int Scene_Pop(void);
extern int Scene_RequestByMode(int idx);
extern int Scene_Run(void);
extern void Scene_SetFunction(void *fn);

int Scene_ReturnToPrevious(void) {
    State_02000ef8 *s = &gSharedState;
    switch (s->state) {
    case 0x16:
    case 0x1c:
    case 0x20:
    case 0x34:
    case 0x36:
        s->state = Scene_Pop();
        *(int *)data_02102b80 = Scene_RequestByMode(s->state);
        Scene_SetFunction(Scene_Run);
        s->flag = 0;
        return 1;
    }
    return 0;
}
