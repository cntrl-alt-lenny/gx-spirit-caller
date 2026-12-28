#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x5b4]; int phase; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_CanActivateDiscardSpellOrPlay(Ov002Effect *self, Ov002Effect *unused1);
extern int Ov002_AskYesNo(int text);
extern void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartTypeZeroMagicCrusher(Ov002Effect *self, Ov002Effect *arg) {
    switch (gOv002_Chain.phase) {
    case 0:
        if (self->category == 3) {
            gOv002_Duel.dialogResult = 1;
        } else if (Ov002_CanActivateDiscardSpellOrPlay(self, arg) == 2) {
            if (gOv002_PlayerTypes[self->player] == 1) {
                gOv002_Duel.dialogResult = 0;
            } else {
                Ov002_AskYesNo(0x10e);
            }
        } else {
            gOv002_Duel.dialogResult = 0;
        }
        gOv002_Chain.phase++;
        return 0;
    case 1:
        self->discardChoice = gOv002_Duel.dialogResult;
        if (gOv002_Duel.dialogResult == 0) return 1;
        Ov002_RequestDiscardAsCost(self->player, 1, 0, 1);
        return 1;
    }
    return 0;
}
