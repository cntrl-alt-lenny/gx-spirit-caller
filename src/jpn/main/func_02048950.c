typedef struct {
    int field_0;
    int field_4;
} Target_t;

extern Target_t *gDwcFriends;
extern char data_020ff844[];
extern int Gp_RequestBuddy(int self, int mode, void *path);
extern int DwcFriends_CheckBuddyResult(int result);

int func_02048950(int a) {
    int r;
    r = Gp_RequestBuddy(gDwcFriends->field_4, a, data_020ff844);
    DwcFriends_CheckBuddyResult(r);
    return r;
}
