#include "../game/ov002_chain.h"

/* Here target 0 of the effect holds the kind of card that was guessed. */

extern int gOv002_PlayerTypes[];

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern int Ov002_AiGuessHandCardKind(int player, int handIndex);

int Ov002_ResolveOminousFortunetelling(Ov002Effect *self, Ov002Effect *previous) {
    int result;
    int id;
    Ov002CardWord *entry;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_RunCanActivateTest(self, previous) == 0) {
            return 0;
        }
        Ov002_RequestRandomHandChoice(1 - self->player, 0);
        return 0x7f;
    case 0x7f:
        EFFECTS.targetIndex = gOv002_Duel.replyValues[0];
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = Ov002_AiGuessHandCardKind(1 - self->player,
                    gOv002_Duel.replyValues[0]);
        } else {
            Ov002_AskFromFourOptions(0x104, 0x1b8, 0x1b9, 0x1ba, 0, 15);
        }
        return 0x7e;
    case 0x7e:
        self->targets[0] = gOv002_Duel.dialogResult;
        Ov002_RequestShowSelection(1 - self->player, self->id, gOv002_Duel.dialogResult);
        return 0x7d;
    case 0x7d:
        entry = &gOv002_Duel.players[(1 - self->player) & 1].hand[EFFECTS.targetIndex];
        Ov002_QueueShowHandCard(1 - self->player, entry->index * 2 + entry->player);
        id = gOv002_Duel.players[(1 - self->player) & 1].hand[EFFECTS.targetIndex].id;
        result = 0;
        switch (self->targets[0]) {
        case 0:
            result = Card_IsMonster(id);
            break;
        case 1:
            result = Card_GetType(id) == CARD_TYPE_SPELL;
            break;
        case 2:
            result = Card_GetType(id) == CARD_TYPE_TRAP;
            break;
        }
        if (result) {
            Ov002_DealEffectDamage(self, 1 - self->player, 700);
        }
        return 0;
    }
    return 0;
}
