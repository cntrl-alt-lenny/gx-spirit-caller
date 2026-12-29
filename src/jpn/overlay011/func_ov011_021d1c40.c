typedef unsigned int u32;
typedef struct {
    char pad0[0x268];
    u32 lo268:5;
    u32 value268:4;
    u32 hi268:23;
    u32 unused26c;
    u32 flags270;
    u32 lo274:9;
    u32 mode274:4;
    u32 value274:8;
    u32 hi274:11;
    u32 unused278, unused27c;
    u32 flags280;
    signed int state:8;
    u32 value284:4;
    u32 idx284:8;
    u32 end284:8;
    u32 hi284:4;
} State;
extern State gOv011_Map;
extern unsigned Ov011_HasNewHighlight(void);
extern void Ov011_UpdateChoice(void);
extern int Ov011_SpendPathTime(void);
extern void Ov011_ScrollToTarget(void);
extern void Ov011_ScrollToPlayer(void);
extern void Ov011_ClearPath(void);
extern void Ov011_GoToArea(void);
extern void Ov011_StartWalking(void);
extern void Ov011_EndWalking(void);
extern int Ov011_HasArrived(void);
extern int Ov011_FinishWalkIfArrived(void);
extern void Ov011_GoToGoal(int idx);
void Ov011_UpdateGoal(void) {
    State *s = &gOv011_Map;
    switch (s->state) {
    case 1:
        if (Ov011_HasNewHighlight() == 0) s->state = 0;
        break;
    case 2:
        if (Ov011_HasArrived() != 0) s->state = 0;
        break;
    case 3:
        if ((s->mode274 == 0 && s->value274 == 20) ||
            (s->mode274 == 1 && s->value274 == 0)) {
            Ov011_EndWalking();
            s->value268 = s->value284;
            s->state = 4;
        }
        break;
    case 4:
        if (Ov011_HasNewHighlight() == 0) {
            s->flags280 |= 0x200;
            Ov011_UpdateChoice();
            Ov011_StartWalking();
            s->state = 5;
        }
        break;
    case 5:
        if (Ov011_HasArrived() != 0) {
            Ov011_EndWalking();
            Ov011_SpendPathTime();
            Ov011_ClearPath();
            Ov011_GoToArea();
            Ov011_ScrollToPlayer();
            s->state = 6;
        }
        break;
    case 6:
        if ((s->mode274 == 0 && s->value274 == 20) ||
            (s->mode274 == 1 && s->value274 == 0)) {
            Ov011_GoToGoal(s->idx284);
            s->state = 7;
        }
        break;
    case 7:
        if (Ov011_FinishWalkIfArrived() == 0) {
            Ov011_ScrollToTarget();
            s->flags270 &= ~0x10000000;
            s->state = 0;
            s->end284 = 0;
        }
        break;
    }
}
