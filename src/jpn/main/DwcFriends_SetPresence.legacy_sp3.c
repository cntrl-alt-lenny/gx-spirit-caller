typedef struct {
    char *data;
} Owner;

typedef struct {
    int _f0;
    Owner *owner; /* +0x4 */
} State;

extern State *gDwcFriends;
extern int DwcLogin_IsLoggedIn(void);
extern int Gp_SetStatus(Owner *self, int mode, char *first, char *second);

int DwcFriends_SetPresence(int id, char *a, char *b) {
    if (gDwcFriends == 0 || DwcLogin_IsLoggedIn() == 0) {
        return 0;
    }
    if (id == -1) {
        id = *(int *)(gDwcFriends->owner->data + 0x214);
    }
    if (a == 0) {
        a = gDwcFriends->owner->data + 0x218;
    }
    if (b == 0) {
        b = gDwcFriends->owner->data + 0x318;
    }
    return Gp_SetStatus(gDwcFriends->owner, id, a, b);
}
