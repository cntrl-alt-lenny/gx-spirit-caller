typedef struct {
    char pad0[0x24];
    int mode;
    char pad1[0x74];
    int count;
} State;
extern State *gDwcControl;
extern void DwcLogin_FailLogin(int a0, int a1);
extern void DwcFriends_FailUpdate(int a0, int a1);
extern void DwcMatch_Fail(int kind, int detail);

int Dwc_CheckGpResult(int code) {
    int sub;
    int kind;
    if (code == 0) return 0;
    switch (code) {
    case 1: kind = 9; sub = -1; break;
    case 2: kind = 9; sub = -2; break;
    case 3: kind = 6; sub = -10; break;
    case 4: kind = 6; sub = -20; break;
    }
    switch (gDwcControl->mode) {
    case 1:
        sub += (int)0xffff11b8;
        DwcLogin_FailLogin(kind, sub);
        break;
    case 2:
        sub += (int)0xffff11b8;
        if (gDwcControl->count < 1) DwcLogin_FailLogin(kind, sub);
        break;
    case 5:
        sub += (int)0xfffec398;
        DwcMatch_Fail(kind, sub);
        break;
    case 4:
        sub += (int)0xfffeeaa8;
        break;
    default:
        sub += (int)0xfffe9c88;
        break;
    }
    DwcFriends_FailUpdate(kind, sub);
    return code;
}


