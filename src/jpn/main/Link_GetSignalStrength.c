/* Link_GetSignalStrength — mode dispatch to two calls */

extern int func_020325e0(void);
extern int WM_GetLinkLevel(void);
extern int func_020454bc(void);

int Link_GetSignalStrength(void)
{
    switch (func_020325e0()) {
    case 1:
        return WM_GetLinkLevel();
    case 2:
        return func_020454bc();
    }
    return 0;
}
