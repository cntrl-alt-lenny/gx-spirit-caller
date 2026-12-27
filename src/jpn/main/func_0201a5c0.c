typedef unsigned int u32;
typedef struct { u32 low:9; u32 seen:1; u32 high:22; } Flags;
typedef struct { char pad[0x8e8]; Flags flags; char gap[0x18]; u32 newbits; } Work;
typedef struct { char pad[0x18]; u32 value:16; u32 other:16; } Entry;
extern char *GetSystemWork(void);
/* This caller supplies no arguments, unlike the four-parameter thunk definition. */
extern int SysWork_GetWeekday();
extern int Store_GetClerk(void);
extern int Store_TakeNewPackMarks(void);
extern int SysWork_CheckFirstShip(void);
extern int SysWork_CheckSecondShip(void);
extern int Store_GetCollectedPacks(void);
extern int Store_GetPresentCount(void);
extern char *SysWork_GetStoryEvent(void);
extern int Duelist_PickCard(int);
extern void Card_GiveWithData(void *, void *);
typedef struct { char pad[0x854]; u32 count1; u32 count2; char gap[8]; u32 bits; } Data;
extern Data data_02105e6c;
int Store_ChooseScripts(int mode) {
    Work *work = (Work *)GetSystemWork();
    int result = 0;
    int item;
    int state;
    u32 bits;
    Entry *entry;
    switch (mode) {
    case 0:
        state = Store_GetClerk();
        if (state != 0) {
            if (state == 2 && work->flags.seen == 0) {
                work->flags.seen = 1;
                result |= 2;
            }
            if (SysWork_GetWeekday() == 3) result |= 4;
            if (Store_TakeNewPackMarks() != 0) result |= 8;
            if (SysWork_CheckFirstShip() != 0) {
                result |= 16;
            } else if (SysWork_CheckSecondShip() != 0) result |= 32;
            if (result == 0) result |= 64;
        } else result |= 1;
        break;
    case 1:
        bits = Store_GetCollectedPacks();
        bits &= ~data_02105e6c.bits;
        if (bits != 0) {
            work->newbits = bits;
            data_02105e6c.bits |= bits;
            result |= 128;
        }
        if (Store_GetPresentCount() != 0) {
            switch (Store_GetClerk()) {
            case 2: case 3:
                item = 31;
                data_02105e6c.count2 -= 5000;
                break;
            case 1:
                item = 30;
                data_02105e6c.count1 -= 5000;
                break;
            }
            entry = (Entry *)SysWork_GetStoryEvent();
            entry->value = Duelist_PickCard(item);
            Card_GiveWithData((void *)((Entry *)SysWork_GetStoryEvent())->value, (void *)1);
            result |= 256;
        }
        result |= 512;
        break;
    }
    return result;
}





