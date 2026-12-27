#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_CountSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetFlipKind(int id);
extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_SetDuelFlag(int bit, int set);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandAttackMonster(void) {
    int i;
    int player = COMMAND_PLAYER;
    int slot = COMMAND.a;
    int targetSlot = COMMAND.b;
    int targetPlayer = COMMAND.c;

    if (COMMAND_QUEUE.step == 0) {
        int attackerCopy = COPY(SLOT(player, slot).card);
        int targetCopy = COPY(SLOT(targetPlayer, targetSlot).card);
        gOv002_Battle.direct = 0;
        gOv002_Battle.player = player;
        gOv002_Battle.other = targetPlayer;
        gOv002_Battle.slot = slot;
        gOv002_Battle.otherSlot = targetSlot;
        gOv002_Battle.packed = attackerCopy;
        gOv002_Battle.revealedId = 0;
        gOv002_Battle.sides[1 - player].packed = targetCopy;
        Ov002_RemoveEffectsById(SLOT(player, PLAYER_EFFECTS).chain, EFFECT_KEY_FACE_DOWN_TARGET, 1);
        if (SLOT(targetPlayer, targetSlot).faceUp == 0 &&
                SLOT(targetPlayer, targetSlot).battlePosition != 0) {
            if (Ov002_CountSlotLinksById(player, slot, EFFECT_KEY_FACE_DOWN_TARGET) != 0) {
                Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 4, EFFECT_KEY_FACE_DOWN_TARGET, 0);
            }
            switch (Ov002_GetSlotCardId(player, slot)) {
            case 0x1433:
                if (EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags) &&
                        Card_GetFlipKind(SLOT(targetPlayer, targetSlot).card.id) == 1) {
                    Ov002_AppendSlotEffect(targetPlayer, targetSlot, 3, 0x1433, 0);
                }
                break;
            case 0x152d:
                if (player == targetPlayer) {
                    break;
                }
            case 0x178d:
                Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 4, EFFECT_KEY_FACE_DOWN_TARGET, 0);
                break;
            }
        }
        for (i = 0; i <= 4; i++) {
            if (i != slot && Ov002_GetSlotCardId(player, i) == ULTIMATE_TYRANNO) {
                SLOT(player, i).counter = 0;
            }
        }
        Ov002_SetPlayerFlag(player, 0x12, 1);
        Ov002_SetDuelFlag(1, 1);
        Ov002_StartScreenCommand(11, slot, targetPlayer, targetSlot);
        COMMAND_QUEUE.step++;
    }
    if (Ov002_IsScreenCommandBusy(11) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
