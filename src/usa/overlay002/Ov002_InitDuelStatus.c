#include "../game/ov002_view.h"

void Ov002_InitDuelStatus(Ov002DuelStatus *status) {
    status->enabled = 1;
    status->visible = 0;
    status->unk60 = 0;
    status->unk8 = 0;
    status->unk24 = 0;
    status->unk28 = 0;
    status->unk3C = 0;
    status->unk40 = 0;
    status->expressions[0] = 0;
    status->expressions[1] = 0;
    status->unk44 = 0;
    status->unk48 = 0;
    status->unk4C = 0;
    status->unk50 = 0;
    status->unk58 = -1;
    status->unk54 = 0;
    status->turnPlayer = -1;
    status->playerScale = 0;
    status->phase = 7;
    status->previousPhase = 7;
    status->resultBanner = 0;
}
