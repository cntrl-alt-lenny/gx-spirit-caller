extern int Dwc_GetSessionState(void);
extern void DwcLogin_FailLogin(int a, int b);
extern void DwcFriends_FailUpdate(int a, int b);
extern void DwcMatch_Fail(int kind, int detail);
extern void Dwc_SetError(int a0, int a1);

int DwcMatch_CheckReportingResult(int code) {
    int sub;
    int kind;
    if (code == 0) {
        return 0;
    }
    switch (code) {
    case 1:
        kind = 6;
        sub = -50;
        break;
    case 2:
        kind = 6;
        sub = -60;
        break;
    case 3:
        kind = 6;
        sub = -30;
        break;
    case 4:
        kind = 6;
        sub = -80;
        break;
    case 5:
        kind = 6;
        sub = -20;
        break;
    }
    switch (Dwc_GetSessionState()) {
    case 2:
        DwcLogin_FailLogin(kind, sub - 64000);
        break;
    case 4:
        DwcFriends_FailUpdate(kind, sub - 74000);
        break;
    case 5:
        DwcMatch_Fail(kind, (sub - 84000));
        break;
    default:
        Dwc_SetError(kind, sub - 94000);
        break;
    }
    return code;
}
