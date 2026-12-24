typedef struct {
    char pad[0xb64];
    int state;
} State;
typedef struct {
    char pad[0x14];
    unsigned int id : 8;
    unsigned int rest : 24;
    int unused;
    unsigned int low : 8;
    signed int value : 8;
    signed int kind : 5;
    unsigned int high : 11;
} Entry;
extern State gSharedState;
extern void Scene_Push(void);
extern int Scene_Pop(void);
extern void Scene_Reset(void);
extern void Duel_SetUpStory(int, int, int);
extern void func_020125ac(int);
extern void SysWork_SetNextScene(int value);
extern int SysWork_GetNextScene(void);
extern char *SysWork_GetStoryEvent(void);
int Scene_FollowStoryFromMapOrRoom(void) {
    State *s = &gSharedState;
    switch (SysWork_GetNextScene()) {
    case 1:
        if (((Entry *)SysWork_GetStoryEvent())->kind == 4) {
            func_020125ac(1);
        } else {
            Duel_SetUpStory(((Entry *)SysWork_GetStoryEvent())->id,
                         ((Entry *)SysWork_GetStoryEvent())->kind,
                         ((Entry *)SysWork_GetStoryEvent())->value);
        }
        Scene_Push();
        s->state = 0x33;
        break;
    case 2: Scene_Reset(); break;
    case 3: Scene_Push(); s->state = 0xd; break;
    case 4: s->state = Scene_Pop() - 1; break;
    case 5: Scene_Push(); s->state = 0x29; break;
    case 6: Scene_Push(); s->state = 3; break;
    case 7: s->state = 0x23; break;
    case 8: Scene_Push(); s->state = 0x21; break;
    case 9: Scene_Push(); s->state = 0x2b; break;
    case 10: Scene_Push(); s->state = 0xb; break;
    default: return 0;
    }
    SysWork_SetNextScene(0);
    return 1;
}
