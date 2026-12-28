#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"

#include "../game/ov002_turn.h"
#include "../game/ov002_prompt.h"

extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_ClearFaceDownEffects(int player, int slot);
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToDuelRecord(int id, int amount);

void Ov002_CommandFlipCard(void) {
    int slot;
    int activation;
    Ov002Slot *entry;
    unsigned int cardId;
    int player;
    int flags;
    int battle;
    int displayedFace;
    int summon;
    int display;

    player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    slot = COMMAND.a;
    cardId = SLOT(player, slot).card.id;
    entry = &SLOT(player, slot);
    flags = COMMAND.c;
    battle = flags & 1;
    summon = flags & 2;
    activation = flags & 4;
    display = flags & 8;
    displayedFace = COMMAND.b;
    if (!cardId) {
        COMMAND_QUEUE.active = 0;
        return;
    }
    switch (COMMAND_QUEUE.ticks) {
    case 0:
        if (battle) {
            BATTLE.revealedId = cardId;
            Ov002_StartScreenCommand(0x47, player, cardId, 0);
        }
        if (activation) {
            Ov002_StartScreenCommand(0x47, player, cardId, 1);
        }
        ++COMMAND_QUEUE.ticks;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x47)) {
            return;
        }
        if (activation) {
            Ov002_WriteSlotFlag(player, slot, 1, 1);
        }
        if (summon) {
            Ov002_WriteSlotFlag(player, slot, 2, 1);
        }
        if (display) {
            Ov002_StartScreenCommand(SCREEN_CHANGE_POSITION,
                    (unsigned short)((player & 1) | ((slot & 31) << 1) |
                                     ((displayedFace & 1) << 14) |
                                     ((entry->battlePosition & 1) << 15)),
                    1, 0);
        } else {
            Ov002_StartScreenCommand(SCREEN_CHANGE_POSITION,
                    (unsigned short)((player & 1) | ((slot & 31) << 1) |
                                     (((1 - entry->faceUp) & 1) << 14) |
                                     ((entry->battlePosition & 1) << 15)),
                    summon ? 0 : 1, 0);
        }
        ++COMMAND_QUEUE.ticks;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(SCREEN_CHANGE_POSITION)) {
            return;
        }
        if (!display) {
            entry->faceUp = entry->faceUp ? 0 : 1;
            if (entry->faceUp) {
                entry->serial = ++DUEL.serial;
            } else {
                Ov002_ClearFaceDownEffects(player, slot);
                if (player == DUEL_INFO.localPlayer && slot <= 4) {
                    Ov002_AddToDuelRecord(0x1c, 1);
                }
            }
            if (slot <= 4) {
                Ov002_WriteSlotFlag(player, slot, 0x13, entry->faceUp);
            }
        }
        if (activation) {
            if (Card_GetType(cardId) == 0x16) {
                Ov002_SetPlayerFlag(player, 0x1a, 1);
            }
            Ov002_StartScreenCommand(0x43, player, cardId, 1);
        }
        SLOT(player, slot).flags |= 0x100;
        ++COMMAND_QUEUE.ticks;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x43)) {
            return;
        }
        Ov002_StartScreenCommand(SCREEN_INVALIDATE_CARD_INFO, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
