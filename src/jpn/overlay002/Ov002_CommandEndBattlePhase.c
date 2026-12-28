#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern int gOv002_PlayerTypes[];

extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern void Ov002_ClearBattleEffects(void);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

/* Only the console running this turn advances the battle step. */
void Ov002_CommandEndBattlePhase(void) {
    u16 removeEffect = COMMAND.a;

    if (DUEL.linked == 0 || gOv002_PlayerTypes[DUEL.turnPlayer] != 2) {
        if (removeEffect != 0) {
            Ov002_RemoveEffectsById(SLOT(DUEL.turnPlayer, PLAYER_EFFECTS).chain, WEATHER_REPORT, 1);
        }
        DUEL.battleStep = 12;
        DUEL.battleStepState = 0;
    }
    DUEL.flags &= ~2;
    DUEL.flags &= ~1;
    Ov002_ClearBattleEffects();
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
