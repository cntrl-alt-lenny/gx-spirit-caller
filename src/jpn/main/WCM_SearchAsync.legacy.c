extern int WCM_EndSearchAsync(int a, int b);
extern int WCM_BeginSearchAsync(int a, int b);

int WCM_SearchAsync(int a, int b) {
    if (a == 0 || b == 0) {
        return WCM_EndSearchAsync(a, b);
    }
    return WCM_BeginSearchAsync(a, b);
}
