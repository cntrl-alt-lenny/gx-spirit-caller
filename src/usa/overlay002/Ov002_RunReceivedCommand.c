typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 state:8; u16 other:8; } State;
typedef struct { char pad[12]; State state; } Control;
typedef struct { char pad[0x80c]; int active; int next; } Work;
typedef struct { char pad[0x300]; u32 flags; } Flags;
extern Control data_ov002_022cdb88;
extern State data_ov002_022cdb94;
extern Work data_ov002_022ce870;
extern u32 data_ov002_022cdb8c;
extern Flags data_ov002_022cd888;
extern void func_ov002_0229cc60(int a, int b, int c);
extern void Ov002_DispatchCommand(void);
extern void func_ov002_021b1378(int arg0, int arg1, int arg2, int arg3);
int Ov002_RunReceivedCommand(void) {
    switch (data_ov002_022cdb88.state.state) {
    case 0:
        func_ov002_0229cc60((int)&data_ov002_022ce870, (int)&data_ov002_022cdb8c, 8);
        data_ov002_022ce870.active = 1;
        data_ov002_022ce870.next = 0;
        data_ov002_022cdb94.state++;
    case 1:
        Ov002_DispatchCommand();
        if (data_ov002_022ce870.active != 0) return 1;
        data_ov002_022cdb94.state++;
    case 2:
        func_ov002_021b1378(8, 0, 0, 0);
        data_ov002_022cd888.flags &= ~4;
        return 1;
    }
    return 1;
}
