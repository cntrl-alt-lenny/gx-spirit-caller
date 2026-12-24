extern char *GetSystemWork(void);
extern void *Duelist_GetState(int x);
extern void Closet_AddItem(int bit);
typedef struct { char pad[0xa68]; unsigned int flags; } Global;
extern Global gSave;
typedef struct { unsigned int a:2; unsigned int b:2; } Bits;
void Duelist_GiveClosetItem(int id, int value) {
    Bits *rec;
    GetSystemWork();
    switch (id) {
    case 0x1b: Closet_AddItem(1); break;
    case 0x3f: Closet_AddItem(2); break;
    case 0x1c: Closet_AddItem(3); break;
    case 0x5e: Closet_AddItem(4); break;
    case 0x19: Closet_AddItem(5); break;
    case 0x3e: Closet_AddItem(9); break;
    case 0x39: Closet_AddItem(0xa); break;
    case 0x29: Closet_AddItem(0x11); break;
    case 0x36: Closet_AddItem(0x13); break;
    case 0x38: Closet_AddItem(0x14); break;
    case 0x35: Closet_AddItem(0x15); break;
    case 0x3a:
    case 0x48: Closet_AddItem(0x16); break;
    case 0x31:
        gSave.flags |= (value & 1) << 6;
        gSave.flags |= ((value & 2) != 0) << 18;
        break;
    case 5:
    case 0x4b:
        gSave.flags |= (value & 1) << 7;
        gSave.flags |= ((value & 2) != 0) << 8;
        break;
    }
    rec = (Bits *)((char *)Duelist_GetState(id) + 0x10);
    rec->b |= value;
}
