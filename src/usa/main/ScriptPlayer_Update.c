/* The script player: eight script slots and the state they share, and the functions next to them. */
#include <nitro/mi.h>

typedef struct Obj27144 Obj27144;
typedef struct Obj28804 Obj28804;
typedef struct { unsigned type; void *ptr; int unk; } Entry;
typedef struct {
    unsigned flag0 : 1;
    unsigned rest : 31;
    unsigned *script;
    int unk8;
    void (*callback)(void *);
    void *arg;
    int count;
    Entry entries[128];
} Slot;
typedef struct {
    int state;
    int current;
    int users;
    int options[3];                 /* all callers set 0 or 1 */
    int sizes[7];
    Slot slots[8];
} Player;
Player data_02194260 = {0};

/* Fill32 uses r0, r1 and r2 for the value, destination and size. */
extern int Script_UpdateAll(Player *p);
extern int Script_DrawAll(Player *p);
extern int Script_CreateObjects(void *slot, unsigned *p);
extern int Script_InitShared(int x);
extern int func_02021b58(void);
extern int func_02021c68(int *p);
extern int func_02023220(int x);
extern int func_02023424(void);
extern int func_02023520(int *p);
extern int func_02023f28(int x);
extern int func_02023f98(void);
extern int func_0202404c(int *p);
extern int func_020243dc(int x);
extern int func_02024494(void);
extern int func_02024594(void *p);
extern int func_02026f84(int x);
extern int func_02026ff4(void);
extern int func_020270f0(Obj27144 *p);
extern int func_02028568(int x);
extern int func_0202864c(void);
extern int func_020287b0(Obj28804 *p);
extern int func_0202a178(int x);
extern int func_0202a1ec(void);
extern int func_0202a2a4(int *p);

int ScriptPlayer_Update(void)
{
    Player *player = &data_02194260;
    switch (player->state) {
    case 0: break;
    case 1: Script_UpdateAll(player); break;
    case 2: break;
    }
    return 1;
}

int ScriptPlayer_Draw(void)
{
    Player *player = &data_02194260;
    switch (player->state) {
    case 0: break;
    case 1:
    case 2: Script_DrawAll(player); break;
    }
    return 1;
}

int ScriptPlayer_SetOption(int option, int value)
{
    data_02194260.options[option] = value;
    return 1;
}

int func_02021150(int option)
{
    return data_02194260.options[option];
}

int ScriptPlayer_SetObjectLimit(int idx, int size)
{
    data_02194260.sizes[idx] = size;
    return 1;
}

void *Script_Open(unsigned *script)
{
    Player *player = &data_02194260;
    Slot *slot;
    int i = 0;

    for (;;) {
        if (player->slots[i].script == 0) break;
        if (++i >= 8) break;
    }
    slot = &player->slots[i];
    Fill32(0, slot, sizeof(Slot));
    slot->script = script;
    if (player->users == 0) {
        Script_InitShared(player->sizes[0]);
        if (func_02021150(1) == 0) {
            func_02023220(player->sizes[1]);
            func_02023f28(player->sizes[2]);
            func_020243dc(player->sizes[3]);
        }
        if (func_02021150(2) == 0) {
            func_02026f84(player->sizes[4]);
            func_02028568(player->sizes[5]);
        }
        func_0202a178(player->sizes[6]);
    }
    for (;;) {
        if ((*script >> 24) == 0) return 0;
        if ((*script >> 24) == 0xf1) {
            slot->count = Script_CreateObjects(slot, script);
            break;
        }
        script++;
    }
    player->users += 1;
    return slot;
}

int Script_Close(Slot *slot)
{
    Player *player = &data_02194260;
    int i;
    Entry *entry;
    if (player->state == 0) return 1;
    if (slot->script == 0) return 0;
    for (i = 0; i < slot->count; i++) {
        entry = &slot->entries[i];
        switch (entry->type) {
        case 0: func_02021c68(entry->ptr); break;
        case 1: func_02023520(entry->ptr); break;
        case 2: func_0202404c(entry->ptr); break;
        case 3: func_02024594(entry->ptr); break;
        case 4: func_020270f0(entry->ptr); break;
        case 5: func_020287b0(entry->ptr); break;
        case 6: func_0202a2a4(entry->ptr); break;
        }
    }
    if (slot->callback != 0) slot->callback(slot->arg);
    Fill32(0, slot, sizeof(Slot));
    if (--player->users == 0) {
        player->state = 0;
        func_02021b58();
        if (func_02021150(1) == 0) {
            func_02023424();
            func_02023f98();
            func_02024494();
        }
        if (func_02021150(2) == 0) {
            func_02026ff4();
            func_0202864c();
        }
        func_0202a1ec();
    }
    return 1;
}

int func_020213d8(Slot *slot)
{
    Player *player = &data_02194260;
    if (player->state != 1) return 1;
    if (slot->script == 0) return 0;
    slot->flag0 = 1;
    player->state = 2;
    return 1;
}
