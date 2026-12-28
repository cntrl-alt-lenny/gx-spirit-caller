#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern Ov002CardWord gOv002_MovingCard;
extern char gOv002_Duel_PlayerFlags[];

extern int gOv002_DuelInfo[];
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_InitSpellOrTrapSlot(int player, int slot, const Ov002CardWord *card, int faceUp);
extern int Ov002_FindInHand(u32 player, u32 copy);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
static inline u16 pair(int lo, int hi) {
    return (unsigned char)lo | ((unsigned char)hi << 8);
}
static inline int word(u16 hi, u16 lo) {
    return lo | (hi << 16);
}

void Ov002_CommandPlaceSpellOrTrap(void) {
    int player, cardId, slot, copy, faceUp, handIndex;
    Ov002CardLocation input, from, to;
    int i, j;

    player = COMMAND_PLAYER;
    input = COMMAND.handPlacement;
    copy = COMMAND.c;
    cardId = COMMAND.a;
    slot = input.area;
    faceUp = input.faceUp;
    handIndex = Ov002_FindInHand(player, copy);
    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(0x44, player, cardId, faceUp);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x44)) {
            return;
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, &DUEL.players[player & 1].hand[handIndex]);
        from.player = (u16)player;
        from.area = HAND;
        from.index = (u16)handIndex;
        from.battlePosition = 0;
        from.faceUp = (u16)faceUp;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0;
        to.battlePosition = 0;
        to.faceUp = (u16)faceUp;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_InitSpellOrTrapSlot(player, slot, &gOv002_MovingCard, faceUp);
        if (faceUp) {
            Ov002_WriteSlotFlag(player, slot, 1, 1);
        }
        Ov002_StartScreenCommand(
                0x18, word((u16)(faceUp ? 3 : 4), (u16)copy), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (!faceUp) {
            if (DUEL.phase == MAIN_PHASE_1) {
                *(int *)(gOv002_Duel_PlayerFlags + (DUEL.turnPlayer & 1) * (int)sizeof(Ov002Player)) |=
                        0x100000;
            }
            if (Card_GetType(cardId) == 0x16) {
                for (i = 0; i < 2; i++) {
                    for (j = 5; j < 10; j++) {
                        if (Ov002_IsCardActiveAt(i, j, ANTI_SPELL_FRAGRANCE)) {
                            Ov002_AppendSlotEffect(player, slot, 8, pair(i, j), 0);
                        }
                    }
                }
            }
            Ov002_StartScreenCommand(0x1c, player, slot, 0);
            if (player == gOv002_DuelInfo[1]) {
                Ov002_AddToDuelRecord(0x1d, 1);
            }
        } else {
            if (Card_GetType(cardId) == 0x17) {
                Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, BUBBLE_ILLUSION, 1);
            }
            Ov002_StartScreenCommand(0x43, player, cardId, 2);
        }
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x1c)) {
            return;
        }
        if (Ov002_IsScreenCommandBusy(0x43)) {
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    }
}
