typedef struct { int v[8]; } Wave;
extern const Wave data_ov003_021cf0f4;
typedef struct { char pad[0x2c]; int field; } Obj;
typedef struct { Obj *objects[18]; } Slot;
typedef struct { Slot slots[5]; char pad[0x50]; } Player;
typedef struct { char pad[0x18]; int x; char rest[0x19c]; Player players[2]; } Context;
extern int data_02104c68[];
extern char data_02104f4c[];
extern char data_021040ac[];
extern int func_0201942c(int id);
extern void func_0201e964(int, int, void *, int, int, int, int, int, int, int, int, int);
void func_ov003_021cd628(Context *base, int side, int slot, int sub, int frame, int a5, int a6) {
    int offset = 0;
    int id = data_02104c68[side];
    int value;
    int select;
    int tile;
    int graphic;
    int coord[2];

    int *p;
    if (id == 0x4b) {
        if (*(unsigned *)(data_02104f4c + 0x928) >= 0x17) offset = 0x20;
    }
    switch (slot) {
    default: case 0: value = 0xc0; break;
    case 1: value = 0x180; break;
    case 2: value = 0x200; break;
    case 3: value = 0x300; break;
    case 4: value = 0x380; break;
    }
    tile = slot + 1;
    if (side != 0) select = 1; else select = 2;
    {
    Wave wave = data_ov003_021cf0f4;
    p = wave.v;
    
    if (slot == 4) {
        coord[0] = (base->x - 0x38) << 12;
        coord[1] = (offset + 0x40 + p[(*(int *)(data_021040ac + 0x38) >> 3) & 7]) << 12;
    } else {
        int y = 0x60;
        if (func_0201942c(id)) y += wave.v[(*(int *)(data_021040ac + 0x38) >> 3) & 7];
        coord[0] = base->x << 12;
        coord[1] = y << 12;
    }
    graphic = base->players[side].slots[slot].objects[sub]->field;
    func_0201e964(select, graphic + frame * 8,
        coord, 0, 0, 0, a5, a6, value << 7, tile << 9, 0, 0);
    }
}
