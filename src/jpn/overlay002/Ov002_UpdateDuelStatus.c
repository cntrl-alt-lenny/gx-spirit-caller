struct Ov002DuelStatus;
#include "../game/ov002_status.h"

extern void Ov002_SetDuelistExpression(Ov002StatusPanel *self, int side, int expression);
extern void Ov002_LoadDuelistPortrait(Ov002StatusPanel *self, int side, int expression);
extern void Ov002_UpdateTurnPlayerStub(Ov002StatusPanel *display, int unused);
extern void Ov002_LoadStatusPhase(Ov002StatusPanel *self, int phase);
extern unsigned int Touch_IsHeld(void);
extern int Ov002_IsWaitingForPlayer(int idx);
extern int gOv002_DuelInfo[];
extern unsigned short gKeys[];

void Ov002_UpdateDuelStatus(Ov002StatusPanel *self) {
    int i;

    if (self->enabled == 0) {
        return;
    }
    if (self->visible != 0 && self->slide < STATUS_SLIDE_END) {
        self->slide++;
    } else if (self->visible == 0 && self->slide > 0) {
        self->slide--;
    }
    self->tick++;
    if (self->visible != 0) {
        for (i = 0; i < 2; i++) {
            if (self->expressionTicks[i] > 0) {
                if (--self->expressionTicks[i] == 0) {
                    Ov002_LoadDuelistPortrait(self, i, 0);
                }
            }
        }
    }
    if (Ov002_IsWaitingForPlayer(gOv002_DuelInfo[1]) == 0) {
        self->promptHidden = 0;
    } else if (Touch_IsHeld() != 0 || gKeys[0x29] != 0) {
        self->promptHidden = 1;
    }
    if (self->pause != 0) {
        self->pause--;
        return;
    }
    if (self->changeTimer > LIFE_COUNT_START) {
        self->changeTimer -= 8;
        if (self->changeTimer == LIFE_COUNT_START) {
            self->pause = 32;
        }
    } else if (self->changeTimer == LIFE_COUNT_START && (self->remaining[0] != 0 ||
            self->remaining[1] != 0)) {
        for (i = 0; i < 2; i++) {
            int delta = self->remaining[i];
            if (delta != 0) {
                int amount = delta >= 0 ? delta : -delta;
                if (amount >= 100) {
                    amount = 100;
                }
                if (delta > 0) {
                    if (self->changeMode != 0 || self->lifePoints[i] != 0) {
                        self->lifePoints[i] += amount;
                    }
                    self->remaining[i] -= amount;
                } else {
                    int value = self->lifePoints[i] - amount;
                    if (value <= 0) {
                        self->lifePoints[i] = 0;
                        self->remaining[i] = 0;
                    } else {
                        self->lifePoints[i] = value < 0 ? 0 : value;
                        self->remaining[i] += amount;
                    }
                }
            }
        }
    } else if (self->changeTimer != 0) {
        if (self->changeMode == LIFE_SET_TOTAL) {
            self->changeTimer = 0;
        } else {
            self->changeTimer -= 16;
        }
        if (self->changeTimer == 0) {
            self->change[1] = 0;
            self->change[0] = 0;
        }
    }
    if (self->changeTimer != 0) {
        switch (self->changeMode) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (self->remaining[i] != 0) {
                    Ov002_SetDuelistExpression(self, i, 1);
                }
            }
            break;
        case 1:
        case 2:
            for (i = 0; i < 2; i++) {
                if (self->remaining[i] != 0) {
                    Ov002_SetDuelistExpression(self, i, 2);
                }
            }
            break;
        }
    }
    if (self->playerScale != 0) {
        if (self->playerScale == 128) {
            Ov002_UpdateTurnPlayerStub(self, self->turnPlayer);
        }
        self->playerScale -= 4;
    }
    if (self->phaseScale != 0) {
        if (self->phaseScale == 128) {
            Ov002_LoadStatusPhase(self, self->phase);
        }
        self->phaseScale -= 8;
    }
}
