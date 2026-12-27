extern void *gDwcControl;
extern int Dwc_HasError(void);
extern int DwcFriends_SetPresence(int id, void *b, char *c);
extern void GsNat_FreeNegotiations(void);
extern void Dwc_SetSessionState(int a);
extern void Gt2_CloseAllConnections(int a);
extern char data_020ff828[];

int func_02046b3c(void) {
    char *obj;
    int kind;

    if (gDwcControl == 0) {
        goto fail;
    }
    if (Dwc_HasError() != 0) {
        goto fail;
    }

    obj = (char *)gDwcControl;
    kind = *(int *)(obj + 0x24);
    if (kind == 5) {
        goto success;
    }
    if (kind == 6) {
        goto success;
    }

fail:
    return -1;

success:
    if (*(unsigned char *)(obj + 0x361) != 0) {
        goto has_flag;
    }

    DwcFriends_SetPresence(1, data_020ff828, 0);
    GsNat_FreeNegotiations();
    Dwc_SetSessionState(3);
    return 1;

has_flag:
    *(char *)(obj + 0x2d) = 1;
    Gt2_CloseAllConnections(*(int *)gDwcControl);
    *(char *)((char *)gDwcControl + 0x2d) = 0;
    return 0;
}
