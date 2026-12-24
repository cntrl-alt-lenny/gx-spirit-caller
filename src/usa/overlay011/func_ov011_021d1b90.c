typedef struct {
    char pad[0x268];
    unsigned int a : 5;
    unsigned int value268 : 4;
    unsigned int b : 23;
    char pad26c[0x14];
    unsigned int flags;
    unsigned int state : 8;
    unsigned int value284 : 4;
    unsigned int c : 20;
} State;
extern State gOv011_Map;
extern void Ov011_UpdateChoice(void);
extern void Ov011_StartWalking(void);

void Ov011_GoToGoalArea(int v) {
    gOv011_Map.value284 = v;
    gOv011_Map.value268 = gOv011_Map.value284;
    gOv011_Map.flags |= 0x200;
    Ov011_UpdateChoice();
    Ov011_StartWalking();
    gOv011_Map.state = 2;
}
