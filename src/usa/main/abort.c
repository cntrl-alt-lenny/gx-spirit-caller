struct Func020a6b30PoolStruct {
    char pad[12];
    int f12;
};
extern struct Func020a6b30PoolStruct data_021a9e50;
extern int func_020aabb8(int x);
extern void exit(int x);

void abort(void) {
    func_020aabb8(1);
    data_021a9e50.f12 = 1;
    exit(1);
}
