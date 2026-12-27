extern int Link_ReadKind(void);
extern void *func_02031e80(void);
extern int func_02031e90(void *obj);
extern int Dwc_GetLocalPlayerId(void);

int Link_GetLocalPlayerId(void) {
    switch (Link_ReadKind()) {
    case 1:
        return func_02031e90(func_02031e80());
    case 2:
        return Dwc_GetLocalPlayerId();
    default:
        return 0;
    }
}
