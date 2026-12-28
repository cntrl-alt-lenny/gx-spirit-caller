typedef struct {
    unsigned int f_0;
    char _pad4[0x19];
    unsigned char f_1d;
    char _pad1e[0xe];
    void (*f_2c)(int a, int b, int c); /* +0x2c */
    int f_30;                          /* +0x30 */
} State;

extern State *gDwcFriends;
extern void Dwc_SetError(int a0, int a1);
extern void DwcFriends_ResetUpdate(void);

void DwcFriends_FailUpdate(int a, int b) {
    if (gDwcFriends == 0) {
        return;
    }
    if (a == 0) {
        return;
    }
    Dwc_SetError(a, b);
    if (gDwcFriends->f_0 != 0 && gDwcFriends->f_0 != 2) {
        gDwcFriends->f_2c(a, gDwcFriends->f_1d, gDwcFriends->f_30);
    }
    DwcFriends_ResetUpdate();
}
