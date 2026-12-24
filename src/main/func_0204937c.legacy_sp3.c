/* func_0204937c: populate 6 fields of the global gDwcFriends struct from
 * params 3-8 (params 1-2 unused), clear 4 flag bytes, set f_0=1, then bump
 * f_1f once conditionally (if f_18==0) and again unconditionally.
 *
 * Every access re-derives the global pointer fresh (two loads: address-of
 * gDwcFriends, then its value) instead of caching it in a register --
 * write each statement directly against the global name, no local copy.
 */

typedef struct {
    unsigned int f_0;
    char _pad4[0x14];
    unsigned int f_18;
    unsigned char f_1c;
    unsigned char f_1d;
    unsigned char f_1e;
    unsigned char f_1f;
    char _pad20[0xc];
    unsigned int f_2c;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
    unsigned int f_3c;
    unsigned int f_40;
} state_0204937c_t;

extern state_0204937c_t *gDwcFriends;

void func_0204937c(int unused0, int unused1, int p2, int p3, int p4, int p5, int p6, int p7) {
    gDwcFriends->f_2c = p2;
    gDwcFriends->f_30 = p3;
    gDwcFriends->f_34 = p4;
    gDwcFriends->f_38 = p5;
    gDwcFriends->f_3c = p6;
    gDwcFriends->f_40 = p7;
    gDwcFriends->f_1d = 0;
    gDwcFriends->f_1e = 0;
    gDwcFriends->f_1f = 0;
    gDwcFriends->f_1c = 0;
    gDwcFriends->f_0 = 1;
    if (gDwcFriends->f_18 == 0) {
        gDwcFriends->f_1f = gDwcFriends->f_1f + 1;
    }
    gDwcFriends->f_1f = gDwcFriends->f_1f + 1;
}
