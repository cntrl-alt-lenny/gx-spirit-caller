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

extern struct G288 data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_CanActivateWithListableCard(void *effect, int);
extern int Ov002_AskYesNo(int text);
extern int Ov002_ChooseListTarget(struct S022438e0 *effect, int b);

int Ov002_ChooseOptionalListTarget(struct S022438e0 *self, int b) {
    if (Ov002_CanActivateWithListableCard(self, b) == 0) {
        return 1;
    }
    if (self->wc == 0) {
        switch (data_ov002_022ce1a8.state) {
        case 0:
            if (data_ov002_022cd664[self->w2.b0] == 1) {
                data_ov002_022cf08c.dialogResult = 1;
            } else {
                Ov002_AskYesNo(0x2f);
            }
            data_ov002_022ce1a8.state++;
            return 0;
        case 1:
            if (data_ov002_022cf08c.dialogResult == 0) {
                return 1;
            }
            data_ov002_022ce1a8.state = 0;
            self->wc = 1;
            return 0;
        }
    }
    return Ov002_ChooseListTarget(self, b);
}
