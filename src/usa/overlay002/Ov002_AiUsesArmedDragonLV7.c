typedef struct Entity {
    unsigned short id;
    unsigned short turn : 1;
} Entity;

extern int Ov002_CountInHand(int player, int code);
extern int func_ov002_02281650(int e, int side, int one);
extern int Ov002_CountFittingSlotsOf(int a, int b);

int Ov002_AiUsesArmedDragonLV7(Entity *e) {
    if (Ov002_CountInHand(e->turn, 0x198c) != 0)
        return 0;
    if (func_ov002_02281650((int)e, 1 - e->turn, 1) != 0)
        return 1;
    return Ov002_CountFittingSlotsOf((int)e, 1 - e->turn) > 1;
}
