extern void *data_0219ec08;
extern int SOCL_CloseAll(void);
extern int SOCL_Close(void *self);
extern int SOCL_IsClosed(void *p);
extern void SOCLi_TrashSocket(void);
extern int CPS_CalmDown(void);
extern void WCM_SetRecvDCFCallback(int callback);

int SOCL_CalmDown(void) {
    int r4;

    if (data_0219ec08 != 0) {
        r4 = SOCL_CloseAll();
        if (r4 == 0) {
            SOCL_Close(data_0219ec08);
            if (SOCL_IsClosed(data_0219ec08) != 0) {
                data_0219ec08 = 0;
            }
            r4 = -26;
        }
        SOCLi_TrashSocket();
    } else {
        if (CPS_CalmDown() == 0) {
            r4 = -26;
        } else {
            WCM_SetRecvDCFCallback(0);
            r4 = 0;
        }
    }
    return r4;
}
