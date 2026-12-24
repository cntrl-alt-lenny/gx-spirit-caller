/* func_ov002_0220b750: returns 1 iff `gOv002_Battle.f_8 == 0`. */

typedef struct {
    char _pad[0x8];
    int  f_8;
} state_022cd3f4_t;

extern state_022cd3f4_t gOv002_Battle;

int func_ov002_0220b750(void) {
    return gOv002_Battle.f_8 == 0;
}
