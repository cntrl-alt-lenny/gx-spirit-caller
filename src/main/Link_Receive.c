extern int Wireless_Receive(int a, int b);
extern int func_02032634(void);
extern int func_02034948(int a, int b);

int Link_Receive(int a, int b) {
    switch (func_02032634()) {
    case 1:
        return Wireless_Receive(a, b);
    case 2:
        return func_02034948(a, b);
    }
    return 0;
}
