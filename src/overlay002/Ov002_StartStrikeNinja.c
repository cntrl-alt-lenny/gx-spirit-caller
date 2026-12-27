typedef unsigned short u16;

struct Entity {
    u16 unk0;
    u16 f0 : 1;
    u16 f1 : 5;
    u16 f6 : 6;
    u16 f12 : 2;
    u16 g0 : 6;
    u16 g6 : 9;
};

struct State { unsigned char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce288;

extern void Ov002_AddPlayerEffect(int player, int b, int c, int d);
extern int Ov002_StartMarkOncePerTurn(struct Entity *effect, int arg);
extern int Ov002_StartRemoveChosenGraveCards(struct Entity *effect, int arg);

void Ov002_StartStrikeNinja(struct Entity *e, int arg)
{
    if (data_ov002_022ce288.step == 0) {
        Ov002_AddPlayerEffect(e->f0, 0x16b8, 1, e->g6);
        Ov002_StartMarkOncePerTurn(e, arg);
    }
    Ov002_StartRemoveChosenGraveCards(e, arg);
}
