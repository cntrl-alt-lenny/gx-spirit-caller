/* Script_GetCurrent: C23-noMMIO — base + index*0x618 (default tier). */
typedef struct { char pad0[0x618]; } Slot;
extern struct {
    int state;
    int current;
    char pad8[0x2c];
    Slot slots[8];
} data_02194260;

Slot *Script_GetCurrent(void) {
    return &data_02194260.slots[data_02194260.current];
}
