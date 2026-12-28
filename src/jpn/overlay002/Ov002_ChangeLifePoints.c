#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_records.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"

enum { LIFE_EFFECT_DAMAGE = 0, LIFE_BATTLE_DAMAGE = 1, LIFE_COST = 2 };

/* This number is not handled by Ov002_StartScreenCommand. */
enum { UNUSED_SCREEN = 73 };

/* Records of the local player. Damage is the full amount dealt to the other player, even above the life
 * points left. */
enum {
    RECORD_MAX_EFFECT_DAMAGE = 1,
    RECORD_EFFECT_DAMAGE = 2,
    RECORD_MAX_BATTLE_DAMAGE = 3,
    RECORD_BATTLE_DAMAGE = 4,
    RECORD_MAX_BATTLE_DAMAGE_OTHER_TURN = 5,
    RECORD_BATTLE_DAMAGE_OTHER_TURN = 6,
    RECORD_DIRECT_DAMAGE = 7,
    RECORD_LETHAL_DAMAGE = 8,
    RECORD_MAX_TURN_DAMAGE = 9,
    RECORD_TURN_DAMAGE = 10,
    RECORD_TOON_DIRECT_DAMAGE = 11,
    RECORD_LIFE_GAINED = 18,
    RECORD_MAX_LIFE = 19,
    RECORD_MAX_LIFE_BEHIND = 20,
    RECORD_LOST_LIFE = 54,
    RECORD_LAST_LOSS_EXACT = 55
};

extern int Card_IsToon(int id);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Check for lethal damage first. The displayed number changes from step 3, the life points themselves
 * after that has finished. */
void Ov002_ChangeLifePoints(int gain) {
    int player;
    int kind, sourceCard, delta;

    player = COMMAND_PLAYER;
    if (gain) {
        delta = COMMAND.a;
    } else {
        delta = -COMMAND.a;
    }
    kind = COMMAND.b;
    sourceCard = COMMAND.c;
    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(SCREEN_CHANGE_LIFE, player, delta,
                (u16)(((unsigned char)kind << 8) | 1));
        if (DUEL.players[player & 1].lifePoints > 0 &&
                DUEL.players[player & 1].lifePoints <= -delta) {
            DUEL.lethalCard = sourceCard;
            switch (sourceCard) {
            case VICTORY_DRAGON:
            case 0x1725:
            case 0x1729:
            case 0x1985:
            case 0x1986:
            case 0x1b2e:
            case 0x1b2f:
                if (BATTLE.direct) {
                    DUEL.players[(1 - player) & 1].matchWinCard = sourceCard;
                }
                break;
            }
        }
        if (player == (DUEL_INFO.localPlayer ^ 1) && delta < 0) {
            if (kind == LIFE_BATTLE_DAMAGE) {
                int amount = -delta;
                Ov002_UpdateDuelRecordMax(RECORD_MAX_BATTLE_DAMAGE, amount);
                Ov002_AddToDuelRecord(RECORD_BATTLE_DAMAGE, amount);
                Ov002_AddToDuelRecord(RECORD_TURN_DAMAGE, amount);
                Ov002_UpdateDuelRecordMax(RECORD_MAX_TURN_DAMAGE,
                        Ov002_GetDuelRecord(RECORD_TURN_DAMAGE));
                if (BATTLE.direct) {
                    Ov002_AddToDuelRecord(RECORD_DIRECT_DAMAGE, amount);
                    if (Card_IsToon(sourceCard)) {
                        Ov002_AddToDuelRecord(RECORD_TOON_DIRECT_DAMAGE, amount);
                    }
                }
                if (DUEL.turnPlayer == (DUEL_INFO.localPlayer ^ 1)) {
                    Ov002_UpdateDuelRecordMax(RECORD_MAX_BATTLE_DAMAGE_OTHER_TURN, amount);
                    Ov002_AddToDuelRecord(RECORD_BATTLE_DAMAGE_OTHER_TURN, amount);
                }
                if (DUEL.players[player & 1].lifePoints > 0 &&
                        DUEL.players[player & 1].lifePoints <= amount &&
                        player == (DUEL_INFO.localPlayer ^ 1)) {
                    Ov002_SetDuelRecord(RECORD_LETHAL_DAMAGE, amount);
                }
            } else if (kind == LIFE_EFFECT_DAMAGE) {
                int amount = -delta;
                Ov002_UpdateDuelRecordMax(RECORD_MAX_EFFECT_DAMAGE, amount);
                Ov002_AddToDuelRecord(RECORD_EFFECT_DAMAGE, amount);
                Ov002_AddToDuelRecord(RECORD_TURN_DAMAGE, amount);
                Ov002_UpdateDuelRecordMax(RECORD_MAX_TURN_DAMAGE,
                        Ov002_GetDuelRecord(RECORD_TURN_DAMAGE));
                if (DUEL.players[player & 1].lifePoints > 0 &&
                        DUEL.players[player & 1].lifePoints <= amount &&
                        player == (DUEL_INFO.localPlayer ^ 1)) {
                    Ov002_SetDuelRecord(RECORD_LETHAL_DAMAGE, amount);
                }
            }
            Ov002_SetDuelRecord(RECORD_LAST_LOSS_EXACT,
                    -delta == DUEL.players[player & 1].lifePoints);
        }
        if (player == DUEL_INFO.localPlayer && delta < 0) {
            Ov002_SetDuelRecord(RECORD_LOST_LIFE, 1);
        }
        if (player == DUEL_INFO.localPlayer && delta > 0) {
            Ov002_AddToDuelRecord(RECORD_LIFE_GAINED, delta);
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_CHANGE_LIFE)) {
            return;
        }
        Ov002_StartScreenCommand(UNUSED_SCREEN, player, delta, kind);
        COMMAND_QUEUE.step++;
        COMMAND_QUEUE.delay = 0;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(UNUSED_SCREEN)) {
            return;
        }
        if (++COMMAND_QUEUE.delay > 10) {
            COMMAND_QUEUE.step++;
        }
        break;
    case 3:
        /* Without the low bit the displayed number starts to change. */
        Ov002_StartScreenCommand(SCREEN_CHANGE_LIFE, player, delta,
                (u16)((unsigned char)kind << 8));
        COMMAND_QUEUE.step++;
        break;
    case 4:
        if (Ov002_IsScreenCommandBusy(SCREEN_CHANGE_LIFE)) {
            return;
        }
        if (delta < 0) {
            int life = DUEL.players[player & 1].lifePoints;
            life += delta;
            if (life < 0) {
                life = 0;
            }
            DUEL.players[player & 1].lifePoints = life;
        } else if (DUEL.players[player & 1].lifePoints != 0) {
            DUEL.players[player & 1].lifePoints += delta;
        }
        if (kind == LIFE_COST && player == DUEL.turnPlayer) {
            /* Kind 1 with a countdown of 2. */
            Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, (2 << 4) | 1, LIFE_ABSORBING_MACHINE,
                    -delta);
        }
        Ov002_UpdateDuelRecordMax(RECORD_MAX_LIFE,
                DUEL.players[DUEL_INFO.localPlayer & 1].lifePoints);
        Ov002_UpdateDuelRecordMax(RECORD_MAX_LIFE_BEHIND,
                DUEL.players[(DUEL_INFO.localPlayer ^ 1) & 1].lifePoints -
                        DUEL.players[DUEL_INFO.localPlayer & 1].lifePoints);
        Ov002_StartScreenCommand(SCREEN_MUSIC, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
