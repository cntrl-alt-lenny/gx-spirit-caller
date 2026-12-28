extern void DwcAuth_SetServerUrl(void *p);

extern int data_020ff890;
extern int gDwcAuthDevServerUrl;
extern int gDwcReleaseServerUrl;

void Dwc_SelectAuthServer(int sel) {
    switch (sel) {
    case 0:
        DwcAuth_SetServerUrl(&data_020ff890);
        break;
    case 1:
        DwcAuth_SetServerUrl(&gDwcAuthDevServerUrl);
        break;
    case 2:
        DwcAuth_SetServerUrl(&gDwcReleaseServerUrl);
        break;
    }
}
