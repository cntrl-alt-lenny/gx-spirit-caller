extern int Link_ReadKind(void);
extern void *func_02031e2c(void);
extern int func_02031e3c(void *obj);
extern int Dwc_GetLocalPlayerId(void);

int Link_GetLocalPlayerId(void) {
    switch (Link_ReadKind()) {
    case 1:
        return func_02031e3c(func_02031e2c());
    case 2:
        return Dwc_GetLocalPlayerId();
    default:
        return 0;
    }
}
