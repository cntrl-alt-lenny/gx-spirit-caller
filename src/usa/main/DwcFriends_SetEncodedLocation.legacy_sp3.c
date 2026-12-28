extern void *gDwcFriends;
extern int DwcLogin_IsLoggedIn(void);
extern int Dwc_EncodeBase64Variant(int src, int len, char *dst, int capacity);
extern int DwcFriends_SetPresence(int id, char *a, char *b);

int DwcFriends_SetEncodedLocation(int a, int b) {
    char buf[0x100];
    int n;
    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    n = Dwc_EncodeBase64Variant(a, b, buf, 0xff);
    if (n == -1) {
        return 0;
    }
    buf[n] = 0;
    return DwcFriends_SetPresence(-1, 0, buf) == 0;
}
