extern int Wireless_IsParent(void);
extern int func_02032634(void);
extern int func_02046ac4(void);

int Link_IsHost(void) {
    switch (func_02032634()) {
    case 1:
        return Wireless_IsParent();
    case 2:
        return func_02046ac4() == 0;
    }
    return 0;
}
