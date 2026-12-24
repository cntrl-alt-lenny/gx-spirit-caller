/* Mail_Add: note that something happened for the first time: the event `id`, the number from
 * SysWork_GetDay and a value go into a ring of the last 80 events. An id whose flag is not set any
 * more is left out. When the last flag is gone, the player gets title 10.
 *
 * data_0210693c lies in the save data. It is 0x1a00 bytes from gSaveState, the variable before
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

extern Save gSave;
extern SaveTail data_0210693c;

extern void PlayerTitle_Unlock(int title);
extern int PlayerTitle_IsUnlocked(int title);
extern u16 SysWork_GetDay(void);

void Mail_Add(int id, int value) {
    Save *save = &gSave;
    Event *event = &gSave.events[data_0210693c.index];
    int i, empty;

    if (!(gSave.open[id >> 5] & (1 << (id & 31)))) return;
    event->id = id;
    event->unk2 = SysWork_GetDay();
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
    if (PlayerTitle_IsUnlocked(10) != 0) return;
    empty = 1;
    for (i = 0; i < 4; i++) {
        if (save->open[i] != 0) {
            empty = 0;
            break;
        }
    }
    if (empty == 1) PlayerTitle_Unlock(10);
}
