#include "../game/ov002_duel.h"

struct S022438e0 {
    char pad0[2];
    struct {
        unsigned short b0 : 1;
        unsigned short rest : 15;
    } w2;
    char pad4[8];
    unsigned short wc;
};

struct G288 {
    char pad[0x5b8];
    int state;
};

extern struct G288 gOv002_Chain;
extern int gOv002_PlayerTypes[];

struct Ov002Effect;
extern int Ov002_CanActivateWithListableCard(void *effect, void *previous);
extern int Ov002_AskYesNo(int text);
extern int Ov002_ChooseListTarget(struct S022438e0 *effect, struct Ov002Effect *b);

int Ov002_ChooseOptionalListTarget(struct S022438e0 *self, struct Ov002Effect *b) {
    if (Ov002_CanActivateWithListableCard(self, b) == 0) {
        return 1;
    }
    if (self->wc == 0) {
        switch (gOv002_Chain.state) {
        case 0:
            if (gOv002_PlayerTypes[self->w2.b0] == 1) {
                gOv002_Duel.dialogResult = 1;
            } else {
                Ov002_AskYesNo(0x2f);
            }
            gOv002_Chain.state++;
            return 0;
        case 1:
            if (gOv002_Duel.dialogResult == 0) {
                return 1;
            }
            gOv002_Chain.state = 0;
            self->wc = 1;
            return 0;
        }
    }
    return Ov002_ChooseListTarget(self, b);
}
