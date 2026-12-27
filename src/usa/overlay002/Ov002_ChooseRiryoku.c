typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 rest:15; };
extern int data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];
extern int data_ov002_022d008c[];
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AiChooseEffectTarget(struct Self *effect, void *previous, int policy);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
int Ov002_ChooseRiryoku(struct Self *self, void *other) {
    switch (data_ov002_022ce1a8[0x16e]) {
    case 0:
        if (Ov002_CountFittingSlots(self) < 2) return 1;
        Ov002_ShowPrompt(self->player, 0x92);
        if (data_ov002_022cd664[self->player] == 1) {
            Ov002_AiChooseEffectTarget(self, other, self->id);
            data_ov002_022ce1a8[0x16e] += 2;
            return 0;
        }
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_FitsUnchosenSlot);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->player, 0x93);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_FitsUnchosenSlot);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022d008c[0x35c], data_ov002_022d008c[0x35d] + data_ov002_022d008c[0x35e]);
            data_ov002_022ce1a8[0x16e]++;
            return 0;
        }
        data_ov002_022ce1a8[0x16e]--;
        return 0;
    default:
        return 1;
    }
}
