/* Dwc_GetLinkLevel: minimal pass-through thunk to WCM_GetLinkLevel. */

extern int WCM_GetLinkLevel(void);

int Dwc_GetLinkLevel(void) {
    return WCM_GetLinkLevel();
}
