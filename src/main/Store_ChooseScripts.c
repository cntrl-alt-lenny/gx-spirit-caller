typedef unsigned int u32;
typedef struct {
    u32 low : 9;
    u32 seen : 1;
    u32 high : 22;
} Flags;

typedef struct {
    char pad[0x8e8];
    Flags flags;
    char gap[0x18];
    u32 newPacks;
} Work;

typedef struct {
    char pad[0x18];
    u32 value : 16;
    u32 other : 16;
} Entry;

struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int SysWork_GetWeekday(void);
extern int Store_GetClerk(void);
extern int Store_TakeNewPackMarks(void);
extern int SysWork_CheckFirstShip(void);
extern int Story_GetChapter(void);
extern int SysWork_CheckSecondShip(void);
extern int Store_GetCollectedPacks(void);
extern int Store_GetPresentCount(void);
struct StoryRequest;
extern struct StoryRequest *SysWork_GetStoryEvent(void);
extern int Duelist_PickCard(int duelist);
extern void Card_GiveWithData(int card, int count);

typedef struct {
    char pad[0x854];
    u32 spentAtTome;
    u32 spentElsewhere;
    char gap[8];
    u32 collected;
} Data;

extern Data data_02105f4c;

int Store_ChooseScripts(int mode) {
    Work *work = (Work *)GetSystemWork();
    int scripts = 0;
    int duelist;
    int clerk;
    u32 collected;
    Entry *entry;

    switch (mode) {
    case 0:
        clerk = Store_GetClerk();
        if (clerk != 0) {
            if (clerk == 2 && work->flags.seen == 0) {
                work->flags.seen = 1;
                scripts |= 2;
            }
            if (SysWork_GetWeekday() == 3) {
                scripts |= 4;
            }
            if (Store_TakeNewPackMarks() != 0) {
                scripts |= 8;
            }
            if (SysWork_CheckFirstShip() != 0 && Story_GetChapter() >= 11) {
                scripts |= 16;
            } else if (SysWork_CheckSecondShip() != 0) {
                scripts |= 32;
            }
            if (scripts == 0) {
                scripts |= 64;
            }
        } else {
            scripts |= 1;
        }
        break;
    case 1:
        collected = Store_GetCollectedPacks();
        collected &= ~data_02105f4c.collected;
        if (collected != 0) {
            work->newPacks = collected;
            data_02105f4c.collected |= collected;
            scripts |= 128;
        }
        if (Store_GetPresentCount() != 0) {
            switch (Store_GetClerk()) {
            case 2:
            case 3:
                duelist = 31;
                data_02105f4c.spentElsewhere -= 5000;
                break;
            case 1:
                duelist = 30;
                data_02105f4c.spentAtTome -= 5000;
                break;
            }
            entry = (Entry *)SysWork_GetStoryEvent();
            entry->value = Duelist_PickCard(duelist);
            Card_GiveWithData(((Entry *)SysWork_GetStoryEvent())->value, 1);
            scripts |= 256;
        }
        scripts |= 512;
        break;
    }
    return scripts;
}
