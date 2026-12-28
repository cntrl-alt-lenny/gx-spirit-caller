extern int WCM_EndSearchAsync(void);
extern int WCM_BeginSearchAsync(void *a, void *b, unsigned int c);

int WCM_SearchAsync(int a, int b, unsigned int options) {
    if (a == 0 || b == 0) {
        return WCM_EndSearchAsync();
    }
    return WCM_BeginSearchAsync((void *)a, (void *)b, options);
}
