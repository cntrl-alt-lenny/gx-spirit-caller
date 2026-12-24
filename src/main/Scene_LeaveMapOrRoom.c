/* Scene_LeaveMapOrRoom: big state-dispatcher. If Scene_FollowStoryFromMapOrRoom() signals busy,
 * return 1 immediately. Otherwise switch on gSharedState.f_3c (current
 * state): most handled states call Scene_Push() then set a new
 * "next action" into gSharedState.f_b64 and return 0; state 0 and any
 * unhandled state return 1; state 4 just returns 0.
 */
typedef struct {
    char _pad0[0x3c];
    int f_3c;
    int f_40;
    char _pad1[0xb64 - 0x44];
    int f_b64;
} state_021040ac_t;

extern state_021040ac_t gSharedState;
extern int Scene_FollowStoryFromMapOrRoom(void);
extern void Scene_Push(void);
extern int Scene_Pop(void);

int Scene_LeaveMapOrRoom(void)
{
    state_021040ac_t *p = &gSharedState;

    if (Scene_FollowStoryFromMapOrRoom() != 0) {
        return 1;
    }

    switch (gSharedState.f_3c) {
    case 1:
        Scene_Push();
        p->f_b64 = 3;
        break;
    case 2:
        switch (gSharedState.f_40) {
        case 1:
            Scene_Push();
            p->f_b64 = 9;
            break;
        case 2:
            Scene_Push();
            p->f_b64 = 0xf;
            break;
        case 3:
            Scene_Push();
            p->f_b64 = 0x13;
            break;
        case 4:
            Scene_Push();
            p->f_b64 = 0x11;
            break;
        }
        break;
    case 3:
        Scene_Push();
        p->f_b64 = 0x2f;
        break;
    case 5:
        switch (gSharedState.f_40) {
        case 1:
            Scene_Push();
            p->f_b64 = 0x31;
            break;
        case 2:
            Scene_Push();
            p->f_b64 = 0x1d;
            break;
        }
        break;
    case 6:
        switch (gSharedState.f_40) {
        case 1:
            Scene_Push();
            p->f_b64 = 0x15;
            break;
        case 2:
            Scene_Push();
            p->f_b64 = 0x35;
            break;
        case 3:
            Scene_Push();
            p->f_b64 = 0x2d;
            break;
        case 4:
            Scene_Push();
            p->f_b64 = 0x37;
            break;
        }
        break;
    case 21:
        Scene_Push();
        p->f_b64 = 7;
        gSharedState.f_3c = 0;
        break;
    case 23:
        gSharedState.f_3c = 1;
        p->f_b64 = Scene_Pop() - 1;
        break;
    case 4:
        break;
    case 0:
    default:
        return 1;
    }
    return 0;
}
