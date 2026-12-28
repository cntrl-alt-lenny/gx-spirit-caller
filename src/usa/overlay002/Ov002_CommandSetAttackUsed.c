#include "../game/ov002_command.h"
#include "game/card_ids.h"

struct State {
    u16 flags, slot, active, cleanup;
    char pad[2052];
    int pending;
};

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_RecordSlotAttack(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_ClearBattleEffects(void);

void Ov002_CommandSetAttackUsed(void) {
    int player, slot, used, cleanup, cardId;

    player = COMMAND_PLAYER;
    slot = COMMAND.a;
    used = COMMAND.b;
    cleanup = COMMAND.c;
    cardId = Ov002_GetSlotCardId(player, slot);
    if (used != 0) {
        Ov002_RecordSlotAttack(player, slot);
        switch (cardId) {
        case BLUE_EYES_WHITE_DRAGON_0FA6:
        case BLUE_EYES_WHITE_DRAGON_0FA7:
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, cardId) == 0) {
                Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, EFFECT_KEY_BLUE_EYES_ATTACK, 0);
            }
            break;
        case RED_EYES_B_DRAGON:
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, cardId) == 0) {
                Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, cardId, 0);
            }
            break;
        }
        if (cleanup != 0) {
            Ov002_ClearBattleEffects();
        }
    } else {
        SLOT(player, slot).flags &= ~SLOT_ATTACK_USED;
    }
    COMMAND_QUEUE.active = 0;
}
