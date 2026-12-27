extern int WCM_GetApMacAddress(void);

int SOCL_LinkIsOn(void) {
    return WCM_GetApMacAddress() != 0;
}
