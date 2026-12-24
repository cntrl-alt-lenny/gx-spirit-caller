typedef struct {
    char pad[0x3c];
    int f3c;
    int f40;
    char pad2[0xb64 - 0x44];
    int state;
} State_02001448;

typedef struct {
    char pad[0x10];
    unsigned int f10;
    unsigned int f14;
} Obj_02001448;

extern State_02001448 gSharedState;
extern int Scene_FollowStoryFromAcademy(void);
extern void Scene_Push(void);
extern Obj_02001448 *SysWork_GetStoryEvent(void);

int Scene_LeaveAcademy(void) {
    State_02001448 *s = &gSharedState;
    Obj_02001448 *o;

    if (Scene_FollowStoryFromAcademy() != 0) {
        return 0;
    }
    switch (gSharedState.f3c - 1) {
    case 0:
        switch (gSharedState.f40) {
        case 1:
            Scene_Push();
            s->state = 0x17;
            break;
        case 2:
            Scene_Push();
            s->state = 0x1f;
            break;
        }
        break;
    case 1:
        switch (gSharedState.f40) {
        case 1:
            Scene_Push();
            s->state = 0x19;
            break;
        case 2:
            Scene_Push();
            s->state = 0x1b;
            break;
        }
        o = SysWork_GetStoryEvent();
        o->f14 &= ~0xff;
        o = SysWork_GetStoryEvent();
        o->f10 &= ~0x200;
        break;
    case 2:
        Scene_Push();
        s->state = 0x2b;
        break;
    case -1:
        return 1;
    }
    return 0;
}
