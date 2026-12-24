typedef struct {
    void *self;          /* +0x00 */
    int a1;              /* +0x04 */
    int f_08;            /* +0x08 */
    unsigned long long f_0c; /* +0x0c */
    int a4;              /* +0x14 */
    int a3;              /* +0x18 */
    unsigned char b_1c;  /* +0x1c */
    unsigned char b_1d;  /* +0x1d */
    unsigned char b_1e;  /* +0x1e */
    unsigned char b_1f;  /* +0x1f */
    int f_20;            /* +0x20 */
    int f_24;            /* +0x24 */
    int a2;              /* +0x28 */
    int f_2c;            /* +0x2c */
    int f_30;            /* +0x30 */
    int f_34;            /* +0x34 */
    int f_38;            /* +0x38 */
    int f_3c;            /* +0x3c */
    int f_40;            /* +0x40 */
    int f_44;            /* +0x44 */
    int f_48;            /* +0x48 */
    int f_4c;            /* +0x4c */
    int f_50;            /* +0x50 */
    int f_54;            /* +0x54 */
    int f_58;            /* +0x58 */
} State;

extern State *gDwcFriends;

void func_020494e0(State *state, int a1, int a2, int a3, int a4) {
    gDwcFriends = state;
    state->self = 0;
    gDwcFriends->a1 = a1;
    gDwcFriends->f_08 = 0;
    gDwcFriends->f_0c = 0;
    gDwcFriends->a4 = a4;
    gDwcFriends->a3 = a3;
    gDwcFriends->b_1c = 0;
    gDwcFriends->b_1d = 0;
    gDwcFriends->b_1e = 0;
    gDwcFriends->b_1f = 0;
    gDwcFriends->f_20 = 0;
    gDwcFriends->f_24 = 0;
    gDwcFriends->a2 = a2;
    gDwcFriends->f_2c = 0;
    gDwcFriends->f_30 = 0;
    gDwcFriends->f_34 = 0;
    gDwcFriends->f_38 = 0;
    gDwcFriends->f_3c = 0;
    gDwcFriends->f_40 = 0;
    gDwcFriends->f_44 = 0;
    gDwcFriends->f_48 = 0;
    gDwcFriends->f_4c = 0;
    gDwcFriends->f_50 = 0;
    gDwcFriends->f_54 = 0;
    gDwcFriends->f_58 = 0;
}
