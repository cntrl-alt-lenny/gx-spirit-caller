#include "../game/ov002_summon.h"
#include "../game/ov002_battle.h"

extern int Card_AllowsSpecialSummonResponse(int a);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_TributeOwnSlots(int player, int mask);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_RunSummonResponseEvent(int event);
extern int Ov002_RunSpecialSummonPlacement(void);
extern int Ov002_AiChooseSummonPosition(int player, int cardId, int faceUp, int tributeCount,
        u16 *tributes, int specialSummon);

int Ov002_RunSelectedSpecialSummon(void) {
    Ov002Selection *summon = &SUMMON;

    switch (summon->phase) {
    case 0:
        if (summon->position == ASK_POSITION) {
            if (PLAYER_TYPE[summon->player] == COMPUTER_PLAYER) {
                DUEL.dialogResult = Ov002_AiChooseSummonPosition(summon->player, summon->card,
                        summon->faceUp, summon->count, summon->list, 1);
            } else {
                Ov002_AskForCardPosition(0xf7, summon->copy, summon->faceUp);
            }
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int tributeMask;
        int i;
        if (summon->position == ASK_POSITION) {
            summon->position = DUEL.dialogResult;
            if (summon->position == SUMMON_ATTACK) {
                summon->faceUp = 1;
            }
        }
        if (summon->faceUp) {
            Ov002_QueueCommand(
                    (summon->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_SUMMON_NOTICE,
                    summon->card, summon->position, 6);
        }
        tributeMask = 0;
        summon->distinct = 0;
        for (i = 0; i < summon->count; i++) {
            Ov002_QueueCommand((u16)(((summon->list[i] & 0xff) ? DUEL_CMD_PLAYER_BIT : 0) |
                                       DUEL_CMD_SHOW_TRIBUTE_SLOT),
                    (unsigned char)(summon->list[i] >> 8), 0, 0);
            if (i == 0 || summon->list[i] != summon->list[i - 1]) {
                summon->distinct++;
            }
        }
        for (i = 0; i < summon->count; i++) {
            u16 tribute = summon->list[i];
            tributeMask |= 1 << (((tribute >> 8) & 0xff) + ((int)(unsigned char)tribute << 4));
        }
        Ov002_TributeOwnSlots(summon->player, tributeMask);
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 2: {
        u16 amount;

        if (summon->savedCard == LAVA_GOLEM || summon->savedCard == 0x1a92) {
            Ov002_AddPlayerEffect(summon->player, (u16)summon->card, 1, 0);
            /* Tributes have been paid. The monster goes on the other side. */
            summon->player ^= 1;
        }
        amount = 0;
        switch (summon->card) {
        case 0x18b4: {
            int total = SUMMON.list[0] * 700;
            if (total > 0xffff) {
                total = 0xffff;
            }
            amount = (u16)total;
            break;
        }
        }
        {
            int side = summon->player;
            int slot = summon->slot;
            int faceUp = summon->faceUp;
            int battlePosition = summon->position;
            Ov002_QueueCommand(DUEL_CMD_MOVE_COPY_AND_SET_SUMMON_FLAGS,
                    (u16)((side & 1) | ((slot & 31) << 1) | 0x40 | ((faceUp & 1) << 14) |
                            ((battlePosition & 1) << 15)),
                    (u16)summon->copy, amount);
        }
        if (Card_AllowsSpecialSummonResponse(summon->card)) {
            SUMMON.phase = 3;
        } else {
            SUMMON.phase = 8;
        }
        return 0;
    }
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return Ov002_RunSummonResponseEvent(RESPOND_SPECIAL_SUMMON);
    default:
        if (Ov002_RunSpecialSummonPlacement()) {
            switch (summon->card) {
            case METALZOA:
            case RED_EYES_BLACK_METAL_DRAGON:
            case 0x196b:
            case 0x196c:
            case 0x196d:
            case 0x196e:
                Ov002_QueueDeckShuffle(summon->player);
            }
            return 1;
        }
        return 0;
    }
}
