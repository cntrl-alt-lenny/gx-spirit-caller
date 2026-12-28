/* The local queue and link message 7 carry the same eight bytes. */
#ifndef GAME_OV002_COMMAND_H_
#define GAME_OV002_COMMAND_H_

#include "game/ov002_command_ids.h"
#include "ov002_field.h"

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 10;                 /* Copy or index, depending on the move. */
} Ov002MoveLocation;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov002CardLocation;

/* P holds the command number and the player in bit 15. A, B and C depend on the handler. */
typedef struct Ov002Command {
    u16 p;
    union {
        u16 a;
        Ov002MoveLocation source;
        Ov002CardLocation placement;
    };
    union {
        u16 b;
        short delta;
        Ov002MoveLocation destination;
        Ov002CardLocation handPlacement;
    };
    u16 c;
} Ov002Command;

#define DUEL_QUEUE_CAPACITY 256
typedef struct {
    Ov002Command current;
    Ov002Command entries[DUEL_QUEUE_CAPACITY];
    u32 count;                      /* 0x808 */
    int active;                     /* 0x80c: dispatch again while set */
    union {
        int step;
        u32 ticks;
    };
    union {
        int remaining;
        int sourceArea;
        int scratch;
        u32 delay;
    };
    Ov002CardWord card;             /* 0x818: copy being moved, also labelled at 022cf088 */
} Ov002CommandQueue;              /* 0x81c bytes, cleared together at duel setup */

extern Ov002CommandQueue gOv002_CommandQueue;
#define COMMAND_QUEUE gOv002_CommandQueue
#define COMMAND COMMAND_QUEUE.current
#define COMMAND_PLAYER ((COMMAND.p & DUEL_CMD_PLAYER_BIT) != 0)

#endif /* GAME_OV002_COMMAND_H_ */
