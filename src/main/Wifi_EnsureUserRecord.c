/* Wifi_EnsureUserRecord — branch dispatch wrapper, returns 0/1 */

struct DwcUserData;

extern int  DWC_CheckUserData(struct DwcUserData *a);
extern void func_02052c38(struct DwcUserData *a);
extern void Dwc_ClearUserDataDirtyFlag(struct DwcUserData *userData);
extern void Dwc_CreateUserRecord(struct DwcUserData *userData, int gameCode);

int Wifi_EnsureUserRecord(struct DwcUserData *a, int gameCode)
{
    if (DWC_CheckUserData(a)) {
        func_02052c38(a);
        return 0;
    }
    Dwc_CreateUserRecord(a, gameCode);
    Dwc_ClearUserDataDirtyFlag(a);
    func_02052c38(a);
    return 1;
}
