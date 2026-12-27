struct Func020a6b30PoolStruct {
    char pad[12];
    int f12;
};
extern struct Func020a6b30PoolStruct data_021a9f30;
extern int func_020aacac(int x);
extern void exit(int x);

void abort(void) {
    func_020aacac(1);
    data_021a9f30.f12 = 1;
    exit(1);
}
