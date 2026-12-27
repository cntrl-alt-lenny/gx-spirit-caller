typedef struct {
    char _pad0[0x14];
    int count; /* +0x14 */
} State;

extern State *gDwcFriends;
extern int DwcFriends_GetFriendProfileId(int index);

int DwcFriends_FindFriendIndex(int key) {
    int i;
    if (gDwcFriends == 0 || key == 0) {
        return -1;
    }
    for (i = 0; i < gDwcFriends->count; i++) {
        if (key == DwcFriends_GetFriendProfileId(i)) {
            return i;
        }
    }
    return -1;
}
