#ifndef GAME_BILLBOARD_COMMANDS_H_
#define GAME_BILLBOARD_COMMANDS_H_

#include <nitro/vec.h>

/* The direct send uses all 18 words. After an inverse matrix, only the last 15 remain. */
typedef struct {
    int commands;
    int popAndMode[2];
    Vec3 rotation[3];
    int position[3];
    int scale[3];
} BillboardCommands;

extern BillboardCommands gG3dBillboardCommands;
extern BillboardCommands gG3dBbyGeCommands;

#endif
