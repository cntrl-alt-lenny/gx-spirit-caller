typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
} Obj;

extern int data_ov002_022d008c[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf08c[];
extern int Ov002_CanActivateOncePerTurn(void *effect, int);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateLightenTheLoad(Obj *self, int arg1) {
    u32 i;
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0) {
        return 0;
    }
    if (*(int *)((char *)data_ov002_022d008c + 0xcf8) != 0) {
        if (Ov002_CountActiveCardsOf(1 - self->bit0, 0x178b, -1) != 0) {
            return 0;
        }
    }
    i = 0;
    if (i < *(u32 *)(data_ov002_022cf098 + (self->bit0 & 1) * 0x868)) {
        do {
            if (Ov002_CountListableCards(self->bit0, self->f0, i) != 0) {
                return 1;
            }
            i++;
        } while (i < *(u32 *)(data_ov002_022cf08c + (self->bit0 & 1) * 0x868 + 0xc));
    }
    return 0;
}
