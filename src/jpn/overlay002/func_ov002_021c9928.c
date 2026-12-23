typedef unsigned int u32;

typedef struct {
    u32 first;
    u32 pad[0x868 / 4 - 1];
} Slot;

typedef struct {
    u32 pad0;
    u32 count : 13;
    u32 rest : 19;
    u32 pad1[3];
} Card;

typedef struct {
    u32 head[11];
    Card cards[105];
    char tail[0x868 - 0x2c - 105 * 0x14];
} Side;

extern Slot data_ov002_022cf098[];
extern Slot data_ov002_022cf09c[];
extern Slot data_ov002_022cf0a0[];
extern Slot data_ov002_022cf0a4[];
extern Slot data_ov002_022cf0a8[];
extern Side data_ov002_022cf08c[];

u32 func_ov002_021c9928(u32 side, int kind)
{
    switch (kind) {
    case 12:
        return data_ov002_022cf0a4[side & 1].first;
    case 13:
        return data_ov002_022cf09c[side & 1].first;
    case 14:
        return data_ov002_022cf0a0[side & 1].first;
    case 15:
        return data_ov002_022cf0a8[side & 1].first;
    case 11:
        return data_ov002_022cf098[side & 1].first;
    }
    return data_ov002_022cf08c[side & 1].cards[kind].count != 0;
}
