#ifndef GAME_OV002_EVENT_DETAIL_H_
#define GAME_OV002_EVENT_DETAIL_H_

#include "ov002_effect.h"

typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 opposingSide : 1;
    u32 flag17 : 1;
    u32 distinct : 2;               /* adjacent repeats count as one tribute */
    u32 : 12;
} Ov002SummonEvent;

/* Each number in the chain's event list selects the view of the corresponding word. */
typedef union {
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 slot : 4;
        u32 : 2;
        u32 bit16 : 1;
        u32 : 15;
    };
    SlotDepartureEvent departure;
    Ov002SummonEvent summon;
    struct { u32 copy : 9, player : 1, hasReason : 1, : 21; } draw;
} Ov002EventDetail;

extern Ov002EventDetail gOv002_Chain_EventDetails[];

#endif
