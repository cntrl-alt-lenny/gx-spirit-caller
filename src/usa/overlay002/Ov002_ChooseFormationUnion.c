/* Ov002_ChooseFormationUnion: outer dispatch on self->f_c (u16 "phase" state,
 * values 1/3 share a body, 2 is separate). The 1/3 body is itself a dense
 * jump table on data_ov002_022ce1a8+0x5b8 (values 0-3, 0/1 share a body).
 * arg1 is an unused-by-this-function pass-through carried only for the two
 * Ov002_ChooseFieldTarget/Ov002_AiChooseEffectTarget forwarding calls (confirmed via
 * the .s: r1 is never written anywhere in this function, yet both callees'
 * own matched signatures take a real 2nd int arg).
 */
typedef struct {
    unsigned short f_0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
    char pad4[0xc - 0x4];
    unsigned short f_c;
} Self;

struct CE288 {
    char pad[0x5b8];
    int f_5b8;
};

extern int data_ov002_022cd664[];
extern struct CE288 data_ov002_022ce1a8;
extern char data_ov002_022d008c[];

extern char *Card_GetName(int id);
extern void Ov002_ShowPrompt(int player, void *text);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_AddTarget(void *effect, int player, int slot);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_ChooseFieldTarget(void *effect, int previous);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseEffectTarget(void *effect, int previous, unsigned short policy);
extern void Ov002_FormatText(void *destination, int format, const char *replacement);

int Ov002_ChooseFormationUnion(Self *self, int arg1) {
    char buf[0x100];

    switch (self->f_c) {
    case 3:
    case 1:
        switch (data_ov002_022ce1a8.f_5b8) {
        case 0:
        case 1:
            self->f_c = 1;
            if (Ov002_ChooseFieldTarget(self, arg1) != 0) {
                data_ov002_022ce1a8.f_5b8 = 2;
            }
            return 0;
        case 2: {
            int v;
            int b0, b1;
            char *val;
            self->f_c = 3;
            if (data_ov002_022cd664[self->bit0] == 1) {
                return Ov002_AiChooseEffectTarget(self, arg1, self->f_0);
            }
            v = Ov002_GetTargetSlot((struct node *)self, 0);
            b1 = (unsigned char)((v & 0xffff) >> 8);
            b0 = v & 0xff;
            val = Card_GetName(Ov002_GetSlotCardId(b0, b1));
            Ov002_FormatText(buf, 0x45, val);
            Ov002_ShowPrompt(self->bit0, buf);
            Ov002_StartSlotSelection(self->bit0, self->f_0, (int)Ov002_EffectFitsSlot);
            data_ov002_022ce1a8.f_5b8 = data_ov002_022ce1a8.f_5b8 + 1;
            return 0;
        }
        case 3:
            if (Ov002_IsTargetPicked() != 0) {
                int d70 = *(int *)(data_ov002_022d008c + 0xd70);
                int d74 = *(int *)(data_ov002_022d008c + 0xd74);
                int d78 = *(int *)(data_ov002_022d008c + 0xd78);
                Ov002_AddTarget(self, d70, d74 + d78);
                return 1;
            }
            data_ov002_022ce1a8.f_5b8 = data_ov002_022ce1a8.f_5b8 - 1;
            return 0;
        }
        break;
    case 2:
        return Ov002_ChooseFieldTarget(self, arg1);
    }
    return 1;
}
