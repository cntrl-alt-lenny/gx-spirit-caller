typedef unsigned short u16;
struct Ov002Self { u16 f0; u16 b0:1; u16 rest:15; };
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021e96a0(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021eb8c8(struct Ov002Self *self, int player, int idx);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern char data_ov002_022cf178[];
extern char data_ov002_022cf17c[];
extern char data_ov002_022d016c[];
int Ov002_CanActivateFuhRinKaZan(struct Ov002Self *self) {
    if (!Ov002_CountFaceUpMonstersOfAttribute(self->b0, 3) && !Ov002_CountFaceUpMonstersOfAttribute(1-self->b0, 3)) return 0;
    if (!Ov002_CountFaceUpMonstersOfAttribute(self->b0, 4) && !Ov002_CountFaceUpMonstersOfAttribute(1-self->b0, 4)) return 0;
    if (!Ov002_CountFaceUpMonstersOfAttribute(self->b0, 5) && !Ov002_CountFaceUpMonstersOfAttribute(1-self->b0, 5)) return 0;
    if (!Ov002_CountFaceUpMonstersOfAttribute(self->b0, 6) && !Ov002_CountFaceUpMonstersOfAttribute(1-self->b0, 6)) return 0;
    if (Ov002_CountSlotsWhere(self, func_ov002_021e96a0)) return 1;
    if (Ov002_CountSlotsWhere(self, func_ov002_021eb8c8)) return 1;
    {
        int player = self->b0;
        int other = 1-player;
        if (*(int *)(data_ov002_022cf178 + (other & 1)*0x868)) return 1;
        if (*(unsigned int *)(data_ov002_022cf17c + (player & 1)*0x868) >= 2) {
            if (*(int *)(data_ov002_022d016c + 0xcf8) == 0 || Ov002_CountActiveCardsOf(other, 0x178b, -1) == 0) return 1;
        }
    }
    return 0;
}
