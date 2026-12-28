#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

extern int Ov002_AskYesNo(int text);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountTributesForSummon(int player, int cardId, int checkNeededCard);
extern int Ov002_CheckEffectActivation(Ov002Effect *self, Ov002Effect *other);
extern int Ov002_ChooseSummonTributes(void);

int Ov002_OfferThreeTributeSummon(void) {
    switch (SUMMON.phase) {
    case 0:
    case 30:
        TURN.dialogResult = 0;
        if (SUMMON.option == 0 &&
                (SUMMON.position == 0 || Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) &&
                Ov002_CountTributesForSummon(SUMMON.player, SUMMON.card, 1) >= 3) {
            u16 id = SUMMON.card;
            Ov002Effect card = {0};
            card.player = SUMMON.player;
            card.slot = 0;
            card.id = id;
            card.copy = SUMMON.copy;
            card.category = 1;
            if (Ov002_CheckEffectActivation(&card, 0) != 0) {
                if (PLAYER_TYPE[SUMMON.player] == COMPUTER_PLAYER) {
                    TURN.dialogResult = 1;
                } else {
                    Ov002_AskYesNo(0x123);
                }
            }
        }
        SUMMON.count = 0;
        SUMMON.phase = 1;
        return 0;
    case 1:
        if (TURN.dialogResult != 0) {
            SUMMON.phase = 31;
        } else {
            SUMMON.phase = 0;
        }
        break;
    }
    return Ov002_ChooseSummonTributes();
}
