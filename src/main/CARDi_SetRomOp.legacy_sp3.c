#include "game/card_service.h"
#include "game/hw_registers.h"

void CARDi_SetRomOp(unsigned int cmd, unsigned int arg) {
    while (REG_ROMCTRL & ROMCTRL_BUSY) {
    }
    REG_AUXSPICNT_H = 0xc0;
    REG_CARD_COMMAND(0) = cmd >> 24;
    REG_CARD_COMMAND(1) = cmd >> 16;
    REG_CARD_COMMAND(2) = cmd >> 8;
    REG_CARD_COMMAND(3) = cmd;
    REG_CARD_COMMAND(4) = arg >> 24;
    REG_CARD_COMMAND(5) = arg >> 16;
    REG_CARD_COMMAND(6) = arg >> 8;
    REG_CARD_COMMAND(7) = arg;
}
