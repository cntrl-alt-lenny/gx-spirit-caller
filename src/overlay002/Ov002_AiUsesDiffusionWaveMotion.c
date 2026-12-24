typedef struct Entity {
    unsigned short id;
    unsigned short turn : 1;
} Entity;

extern int Ov002_CanStillEnterBattlePhase(int side);
extern int func_ov002_02280980(int side);
extern int Ov002_CountMonsters(int side);

int Ov002_AiUsesDiffusionWaveMotion(Entity *e) {
    if (Ov002_CanStillEnterBattlePhase(e->turn) == 0)
        return 0;
    if (func_ov002_02280980(e->turn) <= 0)
        return 0;
    return Ov002_CountMonsters(1 - e->turn) >= 3;
}
