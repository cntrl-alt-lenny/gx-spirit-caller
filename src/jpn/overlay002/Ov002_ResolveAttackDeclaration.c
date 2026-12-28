#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_RecheckAttackChoices(void);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Card_IsElementalHero(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueCommand(u16 command, u16 first, u16 second, u16 third);
extern void Ov002_QueueSetDuelFlag(int bit, int val);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Apply declaration effects, recheck the targets and wait for replies. */
int Ov002_ResolveAttackDeclaration(int player) {
    int other = BATTLE.other;
    int opponent, changed, slot;
    Ov002Slot *backRow;
    char *status;

    switch (DUEL.battleStepState) {
    case 0:
        Ov002_SaveAttackChoices(&gOv002_AttackSnapshot);
        DUEL.battleStepState++;
        /* Fall through. */
    case 1:
        if (Ov002_CountActiveCards(THE_DARK_DOOR)) {
            Ov002_AddPlayerEffect(player, THE_DARK_DOOR, 1,
                    (u16)COPY(SLOT(player, BATTLE.slot).card));
        }
        DUEL.battleStepState++;
        /* Fall through. */
    case 2: {
        opponent = 1 - player;
        backRow = &SLOT(opponent, FIRST_BACK_ROW);
        /* The compiler walks the IDs and the slot status with separate pointers. */
        status = (char *)&DUEL.players[opponent & 1] + FIRST_BACK_ROW * sizeof(Ov002Slot);
        int effectValue = 0;

        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT;
                slot++, backRow++, status += sizeof(Ov002Slot)) {
            if (backRow->card.id == MIRROR_WALL) {
                u32 flags = ((Ov002Player *)status)->slots[0].flags;
                u16 faceUp = ((Ov002Player *)status)->slots[0].active;

                if (EFFECT_ACTIVE(faceUp, flags)) {
                    if (Ov002_GetSlotLinkKind(player, BATTLE.slot, opponent, slot) == 0) {
                        Ov002_QueueCardActivation(opponent, slot, COPY(backRow->card));
                        Ov002_QueueAddSlotEffect(player, BATTLE.slot, (u16)((u8)opponent |
                                ((u8)slot << 8)), 7, effectValue);
                    }
                }
            }
        }
        changed = 0;
        if (Ov002_SlotHasEffect(opponent, PLAYER_EFFECTS, HERO_BARRIER)) {
            if (Ov002_CountFaceUpMonstersWhere(opponent, Card_IsElementalHero)) {
                if (Ov002_IsUnaffectedByTrap(player, BATTLE.slot, 1) == 0) {
                    Ov002_QueueShowCardEffect(opponent, HERO_BARRIER);
                    Ov002_QueueRemoveSlotEffect(opponent, PLAYER_EFFECTS, HERO_BARRIER, 0);
                    changed = 1;
                }
            }
        }
        if (BATTLE.replay == 0) {
            char *row = (char *)&DUEL.players[(1 - player) & 1];
            Ov002Slot *monster = &SLOT(1 - player, 0);

            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += sizeof(Ov002Slot), monster++) {
                if (Ov002_IsCardActiveAt(opponent, slot, 0x19a8)) {
                    if (((Ov002Player *)row)->slots[0].value == 0) {
                        if (!Ov002_SlotHasEffect(opponent, slot, EFFECT_KEY_ONCE_PER_TURN)) {
                            Ov002_QueueCardActivation(opponent, slot, COPY(monster->card));
                            Ov002_QueueAddSlotEffect(opponent, slot, EFFECT_KEY_ONCE_PER_TURN, 2, 0);
                            changed = 1;
                        }
                    }
                }
            }
        }
        if (changed) {
            Ov002_QueueCommand((u16)((player ? SECOND_PLAYER : 0) | DUEL_CMD_NEGATE_ATTACK),
                    (u16)BATTLE.slot, 0, 0);
            return 0;
        }
        DUEL.battleStepState++;
        return 0;
    }

    case 3:
        if (Ov002_RecheckAttackChoices()) {
            return 0;
        }
        if (BATTLE.replay == 0) {
            int rowOffset;
            u32 flags;
            u16 faceUp;

            Ov002_QueueSetDuelFlag(1, 1);
            rowOffset = PLAYER_OFFSET(player);
            flags = FLAGS(rowOffset, BATTLE.slot);
            faceUp = ACTIVE(rowOffset, BATTLE.slot);
            if (EFFECT_ACTIVE(faceUp, flags)) {
                int id = Ov002_GetSlotCardId(player, BATTLE.slot);

                switch (id) {
                case ANCIENT_GEAR_GOLEM:
                case 0x18ac:
                case ANCIENT_GEAR_SOLDIER:
                case ANCIENT_GEAR_ENGINEER: {
                    Ov002Player *field = (Ov002Player *)((char *)&DUEL + rowOffset);
                    Ov002Slot *attacker = &field->slots[BATTLE.slot];

                    Ov002_QueueCardActivation(player, BATTLE.slot, COPY(attacker->card));
                    attacker = &field->slots[BATTLE.slot];
                    Ov002_AddPlayerEffect(1 - player, EFFECT_KEY_ANCIENT_GEAR, 4,
                                        (u16)COPY(attacker->card));
                    break;
                }
                }
            }
            if (player == DUEL_INFO.localPlayer) {
                Ov002_AddToDuelRecord(12, 1);
            }
        }
        {
            int triggerEffect = 0;
            int id = Ov002_GetSlotCardId(player, BATTLE.slot);

            switch (id) {
            case GRAVEKEEPERS_ASSAILANT:
                if (BATTLE.replay == 0) {
                    triggerEffect = 1;
                }
                break;
            case 0x1954:
                triggerEffect = 1;
                break;
            case SUPER_CONDUCTOR_TYRANNO:
                if (BATTLE.replay == 0) {
                    Ov002_QueueAddSlotEffect(player, BATTLE.slot, SUPER_CONDUCTOR_TYRANNO, 2, 0);
                }
                break;
            }
            if (triggerEffect) {
                Ov002CardWord *source = &SLOT(player, BATTLE.slot).card;
                int id = Ov002_GetSlotCardId(player, BATTLE.slot);
                int newDeclaration = BATTLE.replay == 0 ? 1 : 0;
                u32 trigger = ((u32)player << 31) & 0x80000000;
                u32 sourceSlot = BATTLE.slot;
                u32 header = trigger | ATTACK_TRIGGER | ((sourceSlot << 16) & 0x1f0000);

                Ov002_TryTriggerEffect(header | (u16)id, (u16)COPY_AT(source), newDeclaration);
            }
        }
        if (BATTLE.direct == 0) {
            int rowOffset = PLAYER_OFFSET(other);

            if (ACTIVE(rowOffset, BATTLE.otherSlot)) {
                int triggerEffect = 0;
                int id = Ov002_GetSlotCardId(other, BATTLE.otherSlot);

                switch (id) {
                case BLACK_STEGO:
                    triggerEffect = 1;
                    break;
                case 0x1aca:
                    if (BATTLE.replay == 0) {
                        triggerEffect = 1;
                    }
                    break;
                }
                if (triggerEffect) {
                    Ov002CardWord *source = (Ov002CardWord *)((char *)&DUEL + rowOffset +
                            0x30 + SLOT_OFFSET(BATTLE.otherSlot));
                    int id = Ov002_GetSlotCardId(other, BATTLE.otherSlot);
                    int newDeclaration = BATTLE.replay == 0 ? 1 : 0;
                    u32 trigger = ((u32)other << 31) & 0x80000000;
                    u32 sourceSlot = BATTLE.otherSlot;
                    u32 header = trigger | ATTACK_TRIGGER | ((sourceSlot << 16) & 0x1f0000);

                    Ov002_TryTriggerEffect(header | (u16)id, (u16)COPY_AT(source), newDeclaration);
                }
            }
        }
        {
            Ov002Slot *backRow = &SLOT(other, FIRST_BACK_ROW);
            char *status = (char *)&DUEL.players[other & 1] +
                           FIRST_BACK_ROW * sizeof(Ov002Slot);
            u32 trigger = (((u32)other << 31) & 0x80000000) | ATTACK_TRIGGER;
            int slot;

            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT;
                slot++, backRow++, status += sizeof(Ov002Slot)) {
                int id = backRow->card.id;

                switch (id) {
                case FAIRY_BOX:
                case ORDEAL_OF_A_TRAVELER:
                case PREPARE_TO_STRIKE_BACK: {
                    u32 flags = ((Ov002Player *)status)->slots[0].flags;
                    u16 faceUp = ((Ov002Player *)status)->slots[0].active;

                    if (EFFECT_ACTIVE(faceUp, flags)) {
                        int newDeclaration = BATTLE.replay == 0 ? 1 : 0;
                        Ov002CardWord *source = &backRow->card;
                        u32 header = trigger | (((u32)slot << 16) & 0x1f0000);

                        Ov002_TryTriggerEffect(header | (u16)id, (u16)COPY_AT(source), newDeclaration);
                    }
                    break;
                }
                }
            }
        }
        Ov002_RecordEvent(EVENT_ATTACK, BATTLE.replay == 0 ? 1 : 0);
        EFFECTS.chainLength = 0;
        DUEL.battleStepState++;
        return 0;

    case 4:
        if (Ov002_RecheckAttackChoices()) {
            return 0;
        }
        /* After a chain the players can reply again. */
        if (EFFECTS.chainLength == 0) {
            return 1;
        }
        Ov002_RecordEvent(EVENT_REPLY, 0);
        EFFECTS.chainLength = 0;
        return 0;
    }
    return 1;
}
