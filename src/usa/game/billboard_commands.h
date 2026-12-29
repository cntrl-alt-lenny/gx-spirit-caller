#ifndef GAME_BILLBOARD_COMMANDS_H_
#define GAME_BILLBOARD_COMMANDS_H_

#include "game/matrix44.h"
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

struct BillboardMatrix {
    union {
        Matrix44 value;
        int m[16];
        struct { Vec3 axis; int w; } rows[4];
    };
};

#endif
