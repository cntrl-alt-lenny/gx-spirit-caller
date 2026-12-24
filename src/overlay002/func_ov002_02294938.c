typedef struct {
    unsigned short id;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} Self_t;

extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int func_ov002_02294938(Self_t *self, int unused1) {
    int capacity;
    int count;
    count = Ov002_CountListableCards(self->bit0, self->id, 0);
    capacity = Ov002_CountFreeMonsterZones(self->bit0);
    if (Ov002_CanStillEnterBattlePhase(self->bit0) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(self->bit0, 0x17a3, -1) != 0) {
        if (Ov002_CountActiveCardsOf(1 - self->bit0, 0x1398, -1) != 0) {
            return 0;
        }
    }
    if (count >= capacity) {
        count = capacity;
    }
    return count >= 2;
}

