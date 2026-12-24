extern int func_020191dc(int);
extern int func_02011a60(void);
extern int func_02018f4c(void);
extern int func_02018f5c(void);
extern int func_020117b0(int a, int b, int c, int d, int e);

int func_02011ab8(int arg0, int unused1) {
    int v1 = func_020191dc(arg0);
    int v3;
    int v4;
    int v5;

    func_02018f4c();
    v3 = func_02011a60();
    v4 = func_02018f4c();
    v5 = func_02018f5c();
    return func_020117b0(v1, v3, v4, v5, 0);
}
