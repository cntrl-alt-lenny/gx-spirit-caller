#include "../game/ov002_view.h"

void Ov002_InitDuelStatus(Ov002DuelStatus *status) {
    Ov002StatusPanel *panel = &status->panel;

    panel->enabled = 1;
    panel->visible = 0;
    panel->showBattleValues = 0;
    panel->slide = 0;
    panel->lifePoints[0] = 0;
    panel->lifePoints[1] = 0;
    panel->expressionTicks[0] = 0;
    panel->expressionTicks[1] = 0;
    panel->expressions[0] = 0;
    panel->expressions[1] = 0;
    panel->remaining[0] = 0;
    panel->remaining[1] = 0;
    panel->change[0] = 0;
    panel->change[1] = 0;
    panel->changeMode = -1;
    panel->changeTimer = 0;
    panel->turnPlayer = -1;
    panel->playerScale = 0;
    panel->phase = 7;
    panel->previousPhase = 7;
    panel->resultBanner = 0;
}
