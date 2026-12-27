#include "../game/ov002_duel.h"

struct node {
    u16 kind;
    u16 owner:1; u16 slot:5; u16 rest:10;
    u16 pad4;
    u16 count;
    u16 arr8[5];
    u16 f18;
};
struct Node;
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_AskForCoinChoice(int text);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_ResolveDestroyTarget(void *effect, int arg);
int Ov002_ResolveKryuel(struct node *self, int arg) {
    int pair;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            pair = Ov002_GetTargetSlot(self, 0);
            if (Ov002_EffectStillFitsSlot((int)self, (unsigned char)pair, (unsigned char)((u16)pair >> 8))) {
                if (data_ov002_022cd664[self->owner] == 1)
                    data_ov002_022cf08c.dialogResult = Ov002_Random(2);
                else
                    Ov002_AskForCoinChoice(0x38);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        Ov002_RequestCoinToss(self->owner, self->slot, 1, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1] == 0) return 0;
        return Ov002_ResolveDestroyTarget(self, arg);
    }
    return 0;
}
