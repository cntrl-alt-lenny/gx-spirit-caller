extern int Link_ReadKind(void);

int Link_GetKind(void) {
    switch (Link_ReadKind()) {
        case 1: return 1;
        case 2: return 2;
        default: return 0;
    }
}
