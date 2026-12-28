#ifndef GAME_OV002_AI_EVENT_H_
#define GAME_OV002_AI_EVENT_H_

#include "ov002_ai.h"

/* The event detail array is also addressed by its own label at EFFECTS + 0x5fc. */
typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 : 2;
    u32 bit16 : 1;
    u32 : 15;
} Ov002AiEventDetail;

extern Ov002AiEventDetail gOv002_Chain_EventDetails[];

/* Kuriboh and Sebek's Blessing use the low half of the event value. */
typedef struct {
    u16 id;
    u16 player : 1;
    u16 : 15;
    char pad4[0x10];
    u32 amount : 16;
    u32 : 16;
} Ov002AmountEffect;

#endif /* GAME_OV002_AI_EVENT_H_ */
