typedef struct {
    int key;
    int field_4;
    int source;
} Request;

typedef struct {
    char _pad[0x18];
    Request *requests;
} State;

extern State *gDwcFriends;
extern void *DwcLogin_GetUserData(void);
extern int DWC_GetGsProfileId(void *self, Request *request);

int DwcFriends_GetFriendProfileId(int index) {
    Request *requests = gDwcFriends->requests;
    int result;
    if (requests == 0) return 0;
    result = DWC_GetGsProfileId(DwcLogin_GetUserData(), &requests[index]);
    if (result != 0 && result != -1) return result;
    return 0;
}
