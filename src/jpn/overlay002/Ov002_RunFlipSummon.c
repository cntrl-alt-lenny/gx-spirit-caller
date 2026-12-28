#include "../game/ov002_summon.h"
#include "../game/ov002_battle.h"

/* The flip triggers read the location through a separate view of the first word. */
typedef struct {
    u32 player : 1, slot : 4, rest : 27;
} Location;
typedef union {
    Ov002SummonEvent fields;
    struct {
        unsigned long copy : 9, rest : 23;
    } key;
    u32 value;
} SummonMessage;
extern char gOv002_Duel_BattlePosition[];
#define FLIP_TRIGGER(p, s, id) CARD_TRIGGER(TRIGGER_BITS(EVENT_FLIP_SUMMON), p, s, id)
extern int Card_GetFlipKind(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 value, int extra);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern void Ov002_TriggerMysteriousPuppeteer(int summonPlayer, int summonSlot);
extern int Ov002_RunSummonResponseEvent(int event);

int Ov002_RunFlipSummon(void) {
    Ov002Selection *summon = &SUMMON;
    SummonMessage message;
    int slot, pass;
    u32 event;

    switch (summon->phase) {
    case 0:
        Ov002_QueueCommand((summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_SUMMON_NOTICE,
                summon->card, 0, 4);
        if (*(u16 *)(gOv002_Duel_BattlePosition + PLAYER_OFFSET(summon->player) +
                     SLOT_OFFSET(summon->slot))) {
            Ov002_QueueCommand(
                    (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_POSITION,
                    (u16)summon->slot, 1, 1);
            SUMMON.part3 = 1;
        } else {
            Ov002_QueueCommand((summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_CARD,
                    (u16)summon->slot, 1, 2);
            SUMMON.part3 = 0;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        Ov002_QueueCommand((summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_SUMMON,
                summon->card, summon->slot, 1);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        if (Ov002_GetSlotLevel(summon->player, summon->slot) < 3 &&
                Ov002_CountActiveCards(GOBLIN_FAN) > 0) {
            Ov002_QueueShowActiveCardEffects(-1, GOBLIN_FAN);
            Ov002_DestroySlotByCardId(summon->player, summon->slot,
                    Ov002_CountActiveCardsOf(1 - summon->player, GOBLIN_FAN, -1) > 0, summon->card);
            return 1;
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return Ov002_RunSummonResponseEvent(RESPOND_FLIP_SUMMON);
    case 8:
        if (SLOT(summon->player, summon->slot).card.id == 0) {
            return 1;
        }
        Ov002_QueueCommand(
                (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_SUMMON_FLAGS,
                (u16)summon->slot, SUMMON.flags, summon->count);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 9:
        if (Ov002_UpdateDisabledSlotEffects() != 0) {
            return 0;
        }
        Ov002_QueueSetSlotFlag(summon->player, summon->slot, 0x15, 1);
        Ov002_TriggerMysteriousPuppeteer(summon->player, summon->slot);
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (slot != summon->slot && Ov002_IsCardActiveAt(summon->player, slot, 0x18b6)) {
                Ov002_TryTriggerEffect(FLIP_TRIGGER(summon->player, slot, 0x18b6),
                        (u16)(COPY(SLOT(summon->player, slot).card)), 0);
            }
        }
        if (Ov002_SlotHasAttribute(summon->player, summon->slot, 5)) {
            for (pass = 0; pass < 2; pass++) {
                int otherSlot = 0;
                int player = TURN.turnPlayer ^ pass;
                Ov002Slot *card = &SLOT(player, 0);
                for (; otherSlot < MONSTER_SLOTS; otherSlot++, card++) {
                    if (player == summon->player && otherSlot == summon->slot) {
                        continue;
                    }
                    if (Ov002_IsCardActiveAt(player, otherSlot, 0x19f0)) {
                        Ov002_TryTriggerEffect(FLIP_TRIGGER(player, otherSlot, 0x19f0),
                                (u16)(COPY(card->card)), 0);
                    }
                }
            }
        }
        if (Ov002_IsSlotFaceUpWithoutFlags1Or2(summon->player, summon->slot)) {
            message.value = (message.value & ~0x200u) | ((summon->player & 1) << 9);
            message.fields.slot = summon->slot;

            message.fields.faceUp = 1;
            message.fields.position = summon->position & 1;
            message.fields.copy = COPY(SLOT(summon->player, summon->slot).card);

            message.fields.opposingSide = 0;
            message.fields.flag17 = (SUMMON.flags & SUMMON_FLAG_0) > 0;
            message.fields.distinct = 0;
            switch (summon->card) {
            case CRASS_CLOWN:
                if (SUMMON.part3 == 0) {
                    break;
                }
            case DRAGON_SEEKER:
            case 0x120e:
            case INVITATION_TO_A_DARK_SLEEP:
            case BERFOMET:
            case 0x12b4:
            case 0x1334:
            case 0x1341:
            case SWARM_OF_SCARABS:
            case SWARM_OF_LOCUSTS:
            case GUARDIAN_SPHINX:
            case 0x1533:
            case 0x16bc:
            case STEALTH_BIRD:
            case 0x16fd:
            case MANJU_OF_THE_TEN_THOUSAND_HANDS:
            case 0x186e:
            case 0x18ba:
            case 0x18bb:
            case 0x1900:
            case 0x19c6:
            case 0x19f1:
            case 0x1a9f:
                Ov002_TryTriggerEffect(FLIP_TRIGGER(((Location *)summon)->player,
                                               ((Location *)summon)->slot, summon->card),
                        (u16)message.fields.copy, message.value);
                break;
            }
            if (Card_GetFlipKind(summon->card)) {
                event = FLIP_TRIGGER(
                        ((Location *)summon)->player, ((Location *)summon)->slot, summon->card);
                if (Ov002_CheckPackedEffectActivation(event, (u16)message.fields.copy, message.value)) {
                    Ov002_QueueCommand(
                            (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_EFFECT,
                            summon->card, 0, 0);
                    Ov002_TryTriggerEffect(event, (u16)message.key.copy, message.value);
                }
            }
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    return 1;
}
