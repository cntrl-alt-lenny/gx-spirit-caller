#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern struct {
    int unk0, player;
} data_ov002_022cd65c;
extern int Card_IsToon(int id);
extern int Ov002_GetDuelRecord(int id);
extern void Ov002_SetDuelRecord(int id, int value);
extern void Ov002_UpdateDuelRecordMax(int id, int value);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_StartScreenCommand(int command, int args, int, int);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Check for lethal damage when the display starts. Change life points after it finishes. */
void Ov002_ChangeLifePoints(int gain) {
    int side;
    int kind, sourceCard, delta;
    side = COMMAND_PLAYER;
    if (gain) {
        delta = COMMAND.a;
    } else {
        delta = -COMMAND.a;
    }
    kind = COMMAND.b;
    sourceCard = COMMAND.c;
    switch (COMMAND_QUEUE.step) {
    case 0: {

        Ov002_StartScreenCommand(14, side, delta, (u16)(((unsigned char)kind << 8) | 1));
        if (DUEL.players[side & 1].lifePoints > 0 && DUEL.players[side & 1].lifePoints <= -delta) {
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
                    DUEL.players[(1 - side) & 1].matchWinCard = sourceCard;
                }
                break;
            }
        }
        if (side == (data_ov002_022cd65c.player ^ 1) && delta < 0) {
            if (kind == 1) {
                int amount = -delta;
                Ov002_UpdateDuelRecordMax(3, amount);
                Ov002_AddToDuelRecord(4, amount);
                Ov002_AddToDuelRecord(10, amount);
                Ov002_UpdateDuelRecordMax(9, Ov002_GetDuelRecord(10));
                if (BATTLE.direct) {
                    Ov002_AddToDuelRecord(7, amount);
                    if (Card_IsToon(sourceCard)) {
                        Ov002_AddToDuelRecord(11, amount);
                    }
                }
                if (DUEL.turnPlayer == (data_ov002_022cd65c.player ^ 1)) {
                    Ov002_UpdateDuelRecordMax(5, amount);
                    Ov002_AddToDuelRecord(6, amount);
                }
                if (DUEL.players[side & 1].lifePoints > 0 &&
                        DUEL.players[side & 1].lifePoints <= amount &&
                        side == (data_ov002_022cd65c.player ^ 1)) {
                    Ov002_SetDuelRecord(8, amount);
                }
            } else if (kind == 0) {
                int amount = -delta;
                Ov002_UpdateDuelRecordMax(1, amount);
                Ov002_AddToDuelRecord(2, amount);
                Ov002_AddToDuelRecord(10, amount);
                Ov002_UpdateDuelRecordMax(9, Ov002_GetDuelRecord(10));
                if (DUEL.players[side & 1].lifePoints > 0 &&
                        DUEL.players[side & 1].lifePoints <= amount &&
                        side == (data_ov002_022cd65c.player ^ 1)) {
                    Ov002_SetDuelRecord(8, amount);
                }
            }
            Ov002_SetDuelRecord(55, -delta == DUEL.players[side & 1].lifePoints);
        }
        if (side == data_ov002_022cd65c.player && delta < 0) {
            Ov002_SetDuelRecord(54, 1);
        }
        if (side == data_ov002_022cd65c.player && delta > 0) {
            Ov002_AddToDuelRecord(18, delta);
        }
        COMMAND_QUEUE.step++;
        break;
    }
    case 1:
        if (Ov002_IsScreenCommandBusy(14)) {
            return;
        }
        Ov002_StartScreenCommand(73, side, delta, kind);
        COMMAND_QUEUE.step++;
        COMMAND_QUEUE.delay = 0;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(73)) {
            return;
        }
        if (++COMMAND_QUEUE.delay > 10) {
            COMMAND_QUEUE.step++;
        }
        break;
    case 3:
        Ov002_StartScreenCommand(14, side, delta, (u16)((unsigned char)kind << 8));
        COMMAND_QUEUE.step++;
        break;
    case 4:
        if (Ov002_IsScreenCommandBusy(14)) {
            return;
        }
        if (delta < 0) {
            int life = DUEL.players[side & 1].lifePoints;
            life += delta;
            if (life < 0) {
                life = 0;
            }
            DUEL.players[side & 1].lifePoints = life;
        } else if (DUEL.players[side & 1].lifePoints != 0) {
            DUEL.players[side & 1].lifePoints += delta;
        }
        if (kind == 2 && side == DUEL.turnPlayer) {
            Ov002_AppendSlotEffect(side, PLAYER_EFFECTS, 33, LIFE_ABSORBING_MACHINE, -delta);
        }
        Ov002_UpdateDuelRecordMax(19, DUEL.players[data_ov002_022cd65c.player & 1].lifePoints);
        Ov002_UpdateDuelRecordMax(20, DUEL.players[(data_ov002_022cd65c.player ^ 1) & 1].lifePoints -
                                        DUEL.players[data_ov002_022cd65c.player & 1].lifePoints);
        Ov002_StartScreenCommand(8, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
