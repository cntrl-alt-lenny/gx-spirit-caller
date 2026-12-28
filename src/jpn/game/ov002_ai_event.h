#ifndef GAME_OV002_AI_EVENT_H_
#define GAME_OV002_AI_EVENT_H_

#include "ov002_ai.h"

#include "ov002_event_detail.h"

typedef Ov002EventDetail Ov002AiEventDetail;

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
