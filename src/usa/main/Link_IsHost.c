extern int Wireless_IsParent(void);
extern int func_020325e0(void);
extern int func_02046a58(void);

int Link_IsHost(void) {
    switch (func_020325e0()) {
    case 1:
        return Wireless_IsParent();
    case 2:
        return func_02046a58() == 0;
    }
    return 0;
}
