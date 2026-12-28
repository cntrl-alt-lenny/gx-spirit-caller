#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

struct G288 {
    char pad[0x5b8];
    int state;
};

extern struct G288 gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_AskYesNo(int text);
extern int Ov002_ChooseListTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ChooseOptionalListTarget(Ov002Effect *self, Ov002Effect *b) {
    if (Ov002_CanActivateWithListableCard(self, b) == 0) {
        return 1;
    }
    if (self->targets[2] == 0) {
        switch (gOv002_Chain.state) {
        case 0:
            if (gOv002_PlayerTypes[self->player] == 1) {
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
            self->targets[2] = 1;
            return 0;
        }
    }
    return Ov002_ChooseListTarget(self, b);
}
