/* func_0202162c: C23-noMMIO — base + index*0x618 (default tier). */
typedef struct { char pad0[0x618]; } Slot;
extern struct {
    int state;
    int current;
    char pad8[0x2c];
    Slot slots[8];
} data_02194340;

Slot *func_0202162c(void) {
    return &data_02194340.slots[data_02194340.current];
}
