#include "../game/ov002_duel.h"

struct Bits { u16 side:1; u16 pad:11; u16 mode:2; u16 other:1; u16 top:1; };
struct Self { u16 id; struct Bits bits; u16 pad[2]; u16 result; };
struct State { char pad[0x5b4]; int phase; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
struct Ov002Effect;
extern int Ov002_CanActivateDiscardSpellOrPlay(struct Self *self, struct Ov002Effect *arg);
extern int Ov002_AskYesNo(int text);
extern void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly);

int Ov002_StartTypeZeroMagicCrusher(struct Self *self, struct Ov002Effect *arg) {
    switch (gOv002_Chain.phase) {
    case 0:
        if (self->bits.mode == 3) {
            gOv002_Duel.dialogResult = 1;
        } else if (Ov002_CanActivateDiscardSpellOrPlay(self, arg) == 2) {
            if (gOv002_PlayerTypes[self->bits.side] == 1) {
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
        self->result = gOv002_Duel.dialogResult;
        if (gOv002_Duel.dialogResult == 0) return 1;
        Ov002_RequestDiscardAsCost(self->bits.side, 1, 0, 1);
        return 1;
    }
    return 0;
}
