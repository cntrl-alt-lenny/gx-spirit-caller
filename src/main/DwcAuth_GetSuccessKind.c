extern int gDwcAuthResult;

/* 0 from the start of a request, 1 or 2 from its reply. */
int DwcAuth_GetSuccessKind(void) {
    return gDwcAuthResult;
}
