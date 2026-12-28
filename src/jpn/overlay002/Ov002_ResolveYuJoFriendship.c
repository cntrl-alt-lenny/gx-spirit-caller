#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_FindCopyByCardId(int player, u32 cardId);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_QueueSetLifePoints(int player, int lifePoints);

/* Asks the other player to shake hands. If they agree, or if the player shows UNITY from the hand,
 * both get half of all life points, rounded up. */
int Ov002_ResolveYuJoFriendship(Ov002Effect *effect) {
    int handIndex;
    int lifePoints;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (DUEL.replyValues[0] != 0) {
            return 0x78;
        }
        Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FRIENDSHIP),
                0, 0, 0);
        return 0x7e;
    case 0x7e:
        if (Ov002_FindInHandById(effect->player, UNITY) >= 0) {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = 1;
            } else {
                Ov002_AskYesNoAboutCard(0x12b, Ov002_FindCopyByCardId(effect->player, UNITY));
            }
            return 0x7d;
        } else {
            Ov002_ShowPrompt(effect->player, 0x12c);
            return 0;
        }
    case 0x7d:
        if (DUEL.dialogResult == 0) {
            return 0;
        }
        handIndex = Ov002_FindInHandById(effect->player, UNITY);
        Ov002_QueueShowHandCard(effect->player,
                COPY(DUEL.players[effect->player & 1].hand[handIndex]));
        return 0x78;
    case 0x78:
        Ov002_QueueCommand((u16)((effect->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FRIENDSHIP),
                1, 0, 0);
        lifePoints = (DUEL.players[0].lifePoints + DUEL.players[1].lifePoints + 1) >> 1;
        Ov002_QueueSetLifePoints(1 - effect->player, lifePoints);
        Ov002_QueueSetLifePoints(effect->player, lifePoints);
        return 0;
    default:
        return 0;
    }
}
