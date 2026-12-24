extern int Wireless_Receive(int a, int b);
extern int func_020325e0(void);
extern int func_020348f8(int a, int b);

int Link_Receive(int a, int b) {
    switch (func_020325e0()) {
    case 1:
        return Wireless_Receive(a, b);
    case 2:
        return func_020348f8(a, b);
    }
    return 0;
}
