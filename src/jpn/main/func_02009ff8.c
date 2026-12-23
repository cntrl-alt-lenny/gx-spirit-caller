/* func_02009ff8: note that something happened for the first time: the event `id`, the number from
 * func_02019000 and a value go into a ring of the last 80 events. An id whose flag is not set any
 * more is left out. When the last flag is gone, the player gets title 10.
 *
 * data_0210685c lies in the save data. It is 0x1a00 bytes from data_02104e5c, the variable before
 * the save data: in the file that defines both, the compiler reached `index` from there. */
#include "game/types.h"

#define EVENT_COUNT 0x50

typedef struct {
    u16 id : 8;
    u16 unk0_8 : 8;
    u16 unk2;
    u16 unk4_0 : 1;
    u16 unk4_1 : 1;
    u16 unk4_2 : 1;
    u16 value : 7;
    u16 unk4_a : 6;
} Event;

typedef struct {
    char pad0[0x18c4];
    Event events[EVENT_COUNT];
    u16 count;
    u16 index;                      /* the place for the next one */
    u32 open[4];                    /* one bit for each id that has not happened */
} Save;

typedef struct {
    char pad0[0xb6];
    u16 index;                      /* Save.index */
} SaveTail;

extern Save data_02104e6c;
extern SaveTail data_0210685c;

extern void PlayerTitle_Unlock(int title);
extern int func_02009788(int title);
extern u16 func_02019000(void);

void func_02009ff8(int id, int value) {
    Save *save = &data_02104e6c;
    Event *event = &data_02104e6c.events[data_0210685c.index];
    int i, empty;

    if (!(data_02104e6c.open[id >> 5] & (1 << (id & 31)))) return;
    event->id = id;
    event->unk2 = func_02019000();
    event->unk0_8 = 0;
    if (id != 0x79) {
        event->unk4_0 = 1;
        event->unk4_1 = 0;
        event->unk4_2 = 0;
    } else {
        event->unk4_0 = 0;
        event->unk4_1 = 1;
        event->unk4_2 = 1;
    }
    event->value = value;
    if (save->count < EVENT_COUNT) save->count++;
    save->index = (save->index + 1) % EVENT_COUNT;
    save->open[id >> 5] &= ~(1 << (id & 31));
    if (func_02009788(10) != 0) return;
    empty = 1;
    for (i = 0; i < 4; i++) {
        if (save->open[i] != 0) {
            empty = 0;
            break;
        }
    }
    if (empty == 1) PlayerTitle_Unlock(10);
}
