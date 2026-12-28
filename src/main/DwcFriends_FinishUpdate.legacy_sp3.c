/* Ends the update: calls f_2c with 0, b_1d and f_30 and then sets f_0 to 2. */

typedef void (*fn_02048c28_t)(int a, int b, int c);
typedef struct {
    int            f_0;         /* +0x00 */
    char           _pad0[0x19];
    unsigned char  b_1d;        /* +0x1d */
    char           _pad1[0xe];
    fn_02048c28_t  f_2c;        /* +0x2c */
    int            f_30;        /* +0x30 */
} state_02048c28_t;

extern state_02048c28_t *gDwcFriends;

void DwcFriends_FinishUpdate(void) {
    gDwcFriends->f_2c(0, gDwcFriends->b_1d, gDwcFriends->f_30);
    gDwcFriends->f_0 = 2;
}
