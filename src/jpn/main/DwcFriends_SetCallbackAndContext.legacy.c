typedef struct {
    char pad[0x44];
    int f44;
    int f48;
} T_0204965c;

extern T_0204965c *gDwcFriends;

int DwcFriends_SetCallbackAndContext(int a0, int a1) {
    if (gDwcFriends == 0) {
        return 0;
    }
    gDwcFriends->f44 = a0;
    gDwcFriends->f48 = a1;
    return 1;
}
