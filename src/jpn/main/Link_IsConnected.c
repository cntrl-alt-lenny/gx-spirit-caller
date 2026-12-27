/* Link_IsConnected — mode dispatch (1,2) */
extern int Link_ReadKind(void);
extern int Wireless_IsConnected(void);
extern int func_02046a74(void);
extern int data_0219b1fc;

int Link_IsConnected(void) {
    switch (Link_ReadKind()) {
    case 1:
        return Wireless_IsConnected();
    case 2:
        if (data_0219b1fc != 0) {
            if (func_02046a74() >= 2) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
