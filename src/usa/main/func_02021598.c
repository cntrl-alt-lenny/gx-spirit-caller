/* func_02021598: C23-noMMIO -> p=base+idx*0x618; p->f8|=a0; return p->f4!=0. */
typedef struct { int unk0; int script; int flags; char padc[0x60c]; } Slot;
extern struct {
    int state;
    int current;
    char pad8[0x2c];
    Slot slots[8];
} data_02194260;

int func_02021598(int a0) {
    Slot *slot = &data_02194260.slots[data_02194260.current];
    slot->flags |= a0;
    return slot->script != 0;
}
