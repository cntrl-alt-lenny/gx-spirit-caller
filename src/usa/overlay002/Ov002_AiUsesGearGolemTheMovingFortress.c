struct Entity {
    unsigned short id;
    unsigned short player : 1;
    unsigned short slot : 5;
    unsigned short rest : 10;
};
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int flag);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonsters(int arg0);
extern char data_ov002_022cf08c[];

int Ov002_AiUsesGearGolemTheMovingFortress(struct Entity *self) {
    if (Ov002_CanStillEnterBattlePhase(self->player) == 0) return 0;
    if (Ov002_PassesAttackRestrictions(self->player, self->slot, 1) == 0) return 0;
    if (Ov002_CountActiveCards(0x17a6) != 0) return 0;
    if (Ov002_CountMonsters(1 - self->player) == 0) return 0;
    return *(int *)(data_ov002_022cf08c + ((1 - self->player) & 1) * 0x868) < 0x7d0;
}
