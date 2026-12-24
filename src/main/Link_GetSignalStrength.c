/* Link_GetSignalStrength — mode dispatch to two calls */

extern int func_02032634(void);
extern int WM_GetLinkLevel(void);
extern int func_02045564(void);

int Link_GetSignalStrength(void)
{
    switch (func_02032634()) {
    case 1:
        return WM_GetLinkLevel();
    case 2:
        return func_02045564();
    }
    return 0;
}
