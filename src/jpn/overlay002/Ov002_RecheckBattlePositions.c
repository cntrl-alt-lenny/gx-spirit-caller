#include "../game/ov002_effects.h"
#include "game/card_ids.h"

struct Maxima {
    int serial[5][2];
};
extern struct Maxima gOv002_NoPositionRuleSerials;
extern const int gOv002_PositionRuleCardIds[5];

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_QueueChangePosition(int player, int idx, int toggleFace, int minFlipKind, int sourceId,
        int other);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_BeginEventGroupKeepingEvents(void);
extern void Ov002_EndEventGroup(void);

/* Resolve conflicting position rules by the latest placement serial on either side. */
int Ov002_RecheckBattlePositions(void) {
    struct Maxima latest = gOv002_NoPositionRuleSerials;
    int positionEffect[2][MONSTER_SLOTS];
    int changed = 0;
    int activeCount = 0;
    unsigned int rule;
    int player, slot, side, latestSerial, id, serial, applies, changes;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            u32 flags = SLOT(player, slot).flags;
            int disabled = (flags >> 6) & 1;
            int pending = ((flags >> 1) | (flags >> 2)) & 1;
            int faceUp = SLOT(player, slot).faceUp;
            int enabled = faceUp & ~disabled;
            if (enabled & ~pending) {
                if (Ov002_GetSlotCardId(player, slot) == 0x1704) {
                    activeCount++;
                    latest.serial[4][player] = latest.serial[4][player] > SLOT(player, slot).serial
                                                       ? latest.serial[4][player]
                                                       : SLOT(player, slot).serial;
                }
            }
        }
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            u32 flags = SLOT(player, slot).flags;
            int disabled = (flags >> 6) & 1;
            int pending = ((flags >> 1) | (flags >> 2)) & 1;
            int faceUp = SLOT(player, slot).faceUp;
            int enabled = faceUp & ~disabled;
            if (enabled & ~pending) {
                for (rule = 0; rule < 4; rule++) {
                    if (gOv002_PositionRuleCardIds[rule] == Ov002_GetSlotCardId(player, slot)) {
                        activeCount++;
                        latest.serial[rule][player] =
                                latest.serial[rule][player] > SLOT(player, slot).serial
                                        ? latest.serial[rule][player]
                                        : SLOT(player, slot).serial;
                    }
                }
            }
        }
    }
    if (activeCount == 0) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (SLOT(player, slot).card.id != 0 && SLOT(player, slot).faceUp != 0 &&
                    !((SLOT(player, slot).flags >> 1 | SLOT(player, slot).flags >> 2) & 1)) {
                positionEffect[player][slot] = 0;
                latestSerial = -1;
                for (rule = 0; rule < 5; rule++) {
                    id = gOv002_PositionRuleCardIds[rule];
                    for (side = 0; side < 2; side++) {
                        serial = latest.serial[rule][side];
                        if (serial > latestSerial) {
                            applies = 0;
                            switch (id) {
                            case FINAL_ATTACK_ORDERS:
                                applies =
                                        Ov002_IsUnaffectedByTrap(player, slot, player != side) == 0;
                                break;
                            case DRAGON_CAPTURE_JAR:
                                applies = Ov002_IsUnaffectedByTrap(player, slot, player != side) ==
                                                  0 &&
                                          Ov002_GetSlotType(player, slot) == 1;
                                break;
                            case LEVEL_LIMIT_AREA_B:
                                applies = Ov002_IsUnaffectedBySpell(player, slot, player != side) ==
                                                  0 &&
                                          Ov002_GetSlotLevel(player, slot) >= 4;
                                break;
                            case LEVEL_LIMIT_AREA_A:
                                applies = Ov002_IsUnaffectedByTrap(player, slot, player != side) ==
                                                  0 &&
                                          Ov002_GetSlotLevel(player, slot) <= 3;
                                break;
                            case 0x1704:
                                applies = Ov002_IsUnaffectedByTrap(player, slot, player != side) ==
                                                  0 &&
                                          player != side && Ov002_GetSlotType(player, slot) == 10;
                                break;
                            }
                            if (applies) {
                                latestSerial = serial;
                                positionEffect[player][slot] = id;
                            }
                        }
                    }
                }
            }
        }
    }
    for (rule = 0; rule < 5; rule++) {
        if (latest.serial[rule][0] >= 0 || latest.serial[rule][1] >= 0) {
            changes = 0;
            for (side = 0; side < 2; side++) {
                player = DUEL.turnPlayer ^ side;
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (SLOT(player, slot).card.id != 0 && SLOT(player, slot).faceUp != 0 &&
                            gOv002_PositionRuleCardIds[rule] == positionEffect[player][slot]) {
                        applies = 0;
                        switch (gOv002_PositionRuleCardIds[rule]) {
                        case DRAGON_CAPTURE_JAR:
                        case LEVEL_LIMIT_AREA_B:
                            applies = SLOT(player, slot).battlePosition == 0;
                            break;
                        case 0x1704:
                        case FINAL_ATTACK_ORDERS:
                        case LEVEL_LIMIT_AREA_A:
                            applies = SLOT(player, slot).battlePosition;
                            break;
                        }
                        if (applies) {
                            if (changes++ == 0) {
                                Ov002_QueueShowActiveCardEffects(-1, gOv002_PositionRuleCardIds[rule]);
                            }
                            Ov002_BeginEventGroupKeepingEvents();
                            Ov002_QueueChangePosition(player, slot, 0, 0, gOv002_PositionRuleCardIds[rule],
                                    latest.serial[rule][1 - player] >= 0);
                            Ov002_EndEventGroup();
                            changed = 1;
                        }
                    }
                }
            }
        }
    }
    return changed;
}
