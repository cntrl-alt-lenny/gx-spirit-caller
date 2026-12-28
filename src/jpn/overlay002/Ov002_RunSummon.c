#include "../game/ov002_summon.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern char gOv002_Duel_BattlePosition[];
#define SUMMON_COPY(entry) ((entry).card.player + (entry).card.index * 2)
static inline u32 SummonTrigger(u32 player, u32 slot, u32 event, u16 id) {
    return ((player << 31) & 0x80000000) | ((event << 25) & 0x7e000000) | TRIGGER_BITS(0) |
           ((slot << 16) & 0x1f0000) | id;
}
extern int Card_HasSameName(int first, int second);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);
extern int Ov002_CountSlotEffectsByValue(int player, int slot, int effectId, int value);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern void Ov002_QueueSetSlotCounterByAddition(int player, int slot, u32 amount);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_BeginEventGroupKeepingEvents(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_QueueMarkBothPlayersActiveCardsById(int cardId);
extern int Ov002_RunSummonChoices(void);
extern int Ov002_RunNormalSummonOrSet(void);
extern int Ov002_RunFlipSummon(void);
extern int Ov002_RunSpecialSummonPlacement(void);
extern int Ov002_RunSelectedSpecialSummon(void);

int Ov002_RunSummon(void) {
    Ov002Selection *summon = &SUMMON;
    int eventKind;
    int id;
    int faceUp;
    int slotOffset;
    Ov002SummonEvent event;

    if (SUMMON.choosingSummon) {
        if (Ov002_RunSummonChoices()) {
            SUMMON.choosingSummon = 0;
        }
        return 1;
    }
    if (SUMMON.placingSummon) {
        if (SUMMON.linkedPlacement && summon->player == (DUEL_INFO.localPlayer ^ 1)) {
            if (!LINK_BUFFER.placementDone) {
                return 1;
            }
        } else {
            switch (SUMMON.placementKind) {
            case PLACE_NORMAL_OR_SET:
                if (!Ov002_RunNormalSummonOrSet()) {
                    return 1;
                }
                break;
            case PLACE_FLIP:
                if (!Ov002_RunFlipSummon()) {
                    return 1;
                }
                break;
            case PLACE_SPECIAL:
                if (!Ov002_RunSpecialSummonPlacement()) {
                    return 1;
                }
                break;
            case PLACE_SELECTED_SPECIAL:
                if (!Ov002_RunSelectedSpecialSummon()) {
                    return 1;
                }
                break;
            }
            slotOffset = SLOT_OFFSET(summon->slot);
            id = SLOT(summon->player, summon->slot).card.id;
            if (id) {
                int flags;
                faceUp = *(u16 *)((char *)gOv002_Duel_SlotActive + PLAYER_OFFSET(summon->player) +
                                  slotOffset);
                flags = summon->flags;
                event.player = summon->player;
                event.slot = summon->slot;
                event.faceUp = summon->faceUp;
                event.position = summon->position;
                event.copy = SUMMON_COPY(SLOT(summon->player, summon->slot));
                event.opposingSide = (flags & OPPOSING_SIDE) > 0;
                event.flag17 = (flags & SUMMON_FLAG_0) > 0;
                event.distinct = summon->distinct;
                switch (SUMMON.placementKind) {
                case PLACE_NORMAL_OR_SET:
                    eventKind = summon->faceUp ? EVENT_NORMAL_SUMMON : EVENT_SET_MONSTER;
                    break;
                case PLACE_FLIP:
                    eventKind = EVENT_FLIP_SUMMON;
                    break;
                default:
                    eventKind = EVENT_SPECIAL_SUMMON;
                    break;
                }
                if (flags & FROM_GRAVE) {
                    int player = SLOT(summon->player, summon->slot).card.player;
                    int i;
                    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
                        Ov002Slot *entry = DUEL.players[player & 1].slots + i;
                        if (entry->card.id == CARD_OF_SAFE_RETURN && SLOT(player, i).faceUp) {
                            if (EFFECTS.eventDepth) {
                                Ov002_QueueSetSlotCounter(player, i, event.copy);
                            } else {
                                Ov002_TryTriggerEffect(
                                        SummonTrigger(player, i, eventKind, entry->card.id),
                                        (u16)SUMMON_COPY(*entry), *(u32 *)&event);
                            }
                        }
                    }
                }
                if (faceUp) {
                    if (eventKind == EVENT_SPECIAL_SUMMON) {
                        if (summon->card == 0x1744) {
                            Ov002_QueueSetSlotFlag(summon->player, summon->slot, 5, 1);
                        }
                        if (Ov002_GetSlotType(summon->player, summon->slot) == 2) {
                            int player, i, pass;
                            for (pass = 0; pass < 2; pass++) {
                                player = TURN.turnPlayer ^ pass;
                                for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                                    if (Ov002_IsCardActiveAt(player, i, 0x1744) &&
                                            !((SLOT(player, i).flags >> 5) & 1)) {
                                        if (Ov002_TryTriggerEffect(
                                                    SummonTrigger(player, i, eventKind, 0x1744),
                                                    (u16)SUMMON_COPY(SLOT(player, i)),
                                                    *(u32 *)&event)) {
                                            Ov002_QueueSetSlotFlag(player, i, 5, 1);
                                        }
                                    }
                                }
                            }
                        }
                        if (Ov002_GetSlotType(summon->player, summon->slot) == 7) {
                            Ov002_QueueMarkBothPlayersActiveCardsById(CYBER_SUMMON_BLASTER);
                        }
                    }
                    if (!Ov002_IsUnaffectedBySpell(summon->player, summon->slot, 0) &&
                            !*(u16 *)(gOv002_Duel_BattlePosition + PLAYER_OFFSET(summon->player) +
                                      SLOT_OFFSET(summon->slot))) {
                        int player, i, pass;
                        for (pass = 0; pass < 2; pass++) {
                            player = TURN.turnPlayer ^ pass;
                            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
                                if (Ov002_IsCardActiveAt(player, i, STUMBLING)) {
                                    Ov002_TryTriggerEffect(
                                            SummonTrigger(player, i, eventKind, STUMBLING),
                                            (u16)SUMMON_COPY(SLOT(player, i)), *(u32 *)&event);
                                }
                            }
                        }
                    }
                    if (eventKind == EVENT_NORMAL_SUMMON || eventKind == EVENT_SPECIAL_SUMMON) {
                        if (Card_HasSameName(summon->card, HARPIE_LADY) ||
                                Card_HasSameName(summon->card, HARPIE_LADY_SISTERS)) {
                            int i;
                            for (i = 0; i < 2; i++) {
                                int player = TURN.turnPlayer ^ i;
                                if (Ov002_IsCardActiveAt(
                                            player, FIELD_SLOT, HARPIES_HUNTING_GROUND)) {
                                    Ov002_QueueSetSlotCounterByAddition(player, FIELD_SLOT,
                                            1 << ((event.player ^ event.opposingSide) * 16));
                                }
                            }
                        }
                    }
                    if (Ov002_IsSlotFaceUpWithoutFlags1Or2(summon->player, summon->slot)) {
                        switch (id) {
                        case CYBER_RAIDER:
                        case COPYCAT:
                        case BYSER_SHOCK:
                        case 0x14bb:
                        case DARK_JEROID:
                        case 0x1586:
                        case APPRENTICE_MAGICIAN:
                        case GRANADORA:
                        case ELEMENTAL_HERO_BUBBLEMAN:
                        case 0x19c2:
                            Ov002_TryTriggerEffect(SummonTrigger(summon->player, summon->slot,
                                                           eventKind, summon->card),
                                    (u16)event.copy, *(u32 *)&event);
                            break;
                        }
                    }
                    if (id == 0x1a1f) {
                        Ov002_QueueAddSlotEffect(
                                summon->player, summon->slot, (u16)summon->card, 5, 0);
                    }
                    if (eventKind != EVENT_FLIP_SUMMON) {
                        int pass, i;
                        for (pass = 0; pass < 2; pass++) {
                            int player = TURN.turnPlayer ^ pass;
                            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                                if (Ov002_IsCardActiveAt(player, i, KING_TIGER_WANGHU)) {
                                    Ov002_TryTriggerEffect(
                                            SummonTrigger(player, i, eventKind, KING_TIGER_WANGHU),
                                            (u16)SUMMON_COPY(SLOT(player, i)), *(u32 *)&event);
                                }
                            }
                        }
                    }
                    if (eventKind != EVENT_SPECIAL_SUMMON) {
                        int i;
                        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                            if (Ov002_IsCardActiveAt(
                                        1 - summon->player, i, SLIFER_THE_SKY_DRAGON)) {
                                Ov002_TryTriggerEffect(SummonTrigger(1 - summon->player, i,
                                                               eventKind, SLIFER_THE_SKY_DRAGON),
                                        (u16)SUMMON_COPY(SLOT(1 - summon->player, i)),
                                        *(u32 *)&event);
                            }
                        }
                    }
                    if (eventKind == EVENT_NORMAL_SUMMON) {
                        int i;
                        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                            if (Ov002_IsCardActiveAt(
                                        1 - summon->player, i, RAVIEL_LORD_OF_PHANTASMS)) {
                                Ov002_TryTriggerEffect(SummonTrigger(1 - summon->player, i,
                                                               eventKind, RAVIEL_LORD_OF_PHANTASMS),
                                        (u16)SUMMON_COPY(SLOT(1 - summon->player, i)),
                                        *(u32 *)&event);
                            }
                        }
                    }
                }
                Ov002_RecordEvent((u16)eventKind, *(u32 *)&event);
                if (faceUp && eventKind == EVENT_NORMAL_SUMMON) {
                    if (TURN.turnPlayer == summon->player) {
                        int level = Ov002_GetSlotLevel(summon->player, summon->slot);
                        int count = Ov002_CountSlotEffectsByValue(
                                summon->player, PLAYER_EFFECTS, DORA_OF_FATE, level + 1);
                        if (count) {
                            int i;
                            Ov002_QueueShowCardEffect(summon->player, DORA_OF_FATE);
                            Ov002_BeginEventGroupKeepingEvents();
                            for (i = 0; i < count; i++) {
                                Ov002_QueueLoseLifePointsByEffect(
                                        1 - summon->player, (level + 1) * 500, 1, DORA_OF_FATE);
                            }
                            Ov002_EndEventGroup();
                        }
                        Ov002_QueueRemoveSlotEffect(
                                summon->player, PLAYER_EFFECTS, DORA_OF_FATE, 1);
                    }
                    if (id == 0x133d || id == NUVIA_THE_WICKED) {
                        Ov002_QueueCardActivation(summon->player, summon->slot, summon->copy);
                        Ov002_BeginEventGroupKeepingEvents();
                        Ov002_DestroySlotByCardId(summon->player, summon->slot, 0, 0);
                        Ov002_EndEventGroup();
                    }
                }
            }
            if (SUMMON.linkedPlacement && summon->player == DUEL_INFO.localPlayer) {
                Ov002_SendShortLinkMessage(LINK_PLACEMENT_ACK, 0, 0, 0);
            }
        }
        SUMMON.placingSummon = 0;
        return 1;
    }
    return 0;
}
