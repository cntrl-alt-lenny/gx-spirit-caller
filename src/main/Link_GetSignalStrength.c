/* Link_GetSignalStrength — mode dispatch to two calls */

extern int Link_ReadKind(void);
extern int WM_GetLinkLevel(void);
extern int Dwc_GetLinkLevel(void);

int Link_GetSignalStrength(void) {
    switch (Link_ReadKind()) {
    case 1:
        return WM_GetLinkLevel();
    case 2:
        return Dwc_GetLinkLevel();
    }
    return 0;
}
