/* WM_Reset: StyleA dd30-family (dc30 guard variant); K2=1. */
typedef struct Callback Callback;
extern int WMi_CheckStateEx(int a, int b);
extern int WMi_CheckIdle(int a0);
extern void WMi_SetCallbackTable(int code, int x);
extern int WMi_SendCommand(int code, int z);
int WM_Reset(void (*callback)(Callback *)) {
    int r = WMi_CheckIdle((int)callback);
    if (r != 0) return r;
    WMi_SetCallbackTable(1, (int)callback);
    r = WMi_SendCommand(1, 0);
    return r == 0 ? 2 : r;
}
