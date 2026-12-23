typedef struct {
    char _pad0[0x14];
    int count; /* +0x14 */
} State;

extern State *data_0219dba0;
extern int func_02049118(int i);

int func_020490ac(int key) {
    int i;
    if (data_0219dba0 == 0 || key == 0) {
        return -1;
    }
    for (i = 0; i < data_0219dba0->count; i++) {
        if (key == func_02049118(i)) {
            return i;
        }
    }
    return -1;
}
