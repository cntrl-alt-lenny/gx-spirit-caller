/* DwcFriends_ResetUpdate: null-check global ptr + 3-field clear. Clears word at +0
 * and bytes at +0x1e / +0x1f. Reloads global pointer between each write.
 */

typedef struct {
    unsigned int  f_0;
    char          _pad0[0x1a];
    unsigned char f_1e;
    unsigned char f_1f;
} state_02048ed4_t;

extern state_02048ed4_t *gDwcFriends;

void DwcFriends_ResetUpdate(void) {
    if (gDwcFriends == 0) return;
    gDwcFriends->f_0 = 0;
    gDwcFriends->f_1e = 0;
    gDwcFriends->f_1f = 0;
}
