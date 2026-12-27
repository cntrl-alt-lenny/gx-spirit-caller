/* Ov002_ChooseScrollOfBewitchment: dispatch on data_ov002_022ce288.f_5b8 (0 and 1 share
 * a body; 2 and 3 each have their own body; default returns 1).
 */
typedef struct {
    unsigned short f_0;
    unsigned short bit0 : 1;
} Self;

struct CE288 {
    char pad[0x5b8];
    int f_5b8;
};

extern struct CE288 data_ov002_022ce288;
extern char data_ov002_022d0e6c[];

extern int Ov002_ChooseEquipTarget(Self *effect, int previous);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *self, int arg1);
extern int Ov002_GetSlotAttribute(int a, int b);
extern void Ov002_RequestAttribute(int player, int effectId, int low, int high);
extern void Ov002_AppendEffectChoice(Self *self, unsigned short val);
extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);

int Ov002_ChooseScrollOfBewitchment(Self *self, int arg1) {
    switch (data_ov002_022ce288.f_5b8) {
    case 0:
    case 1:
        if (Ov002_ChooseEquipTarget(self, arg1) != 0) {
            data_ov002_022ce288.f_5b8 = 2;
        }
        return 0;
    case 2: {
        int v = Ov002_GetTargetSlot((struct node *)self, 0);
        int b0 = v & 0xff;
        int b1 = (unsigned char)((v & 0xffff) >> 8);
        int shift = Ov002_GetSlotAttribute(b0, b1);
        Ov002_RequestAttribute(self->bit0, self->f_0, 1, (1 << shift) ^ 0xff);
        data_ov002_022ce288.f_5b8++;
        return 0;
    }
    case 3: {
        unsigned short val = *(unsigned short *)(data_ov002_022d0e6c + 0xb2);
        Ov002_AppendEffectChoice(self, val);
        Ov002_RequestCardPromptWithValue(1 - self->bit0, 0x171f, val);
        data_ov002_022ce288.f_5b8++;
        return 0;
    }
    default:
        return 1;
    }
}
