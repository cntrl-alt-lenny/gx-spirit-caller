typedef unsigned long long u64;
struct Table { int a[12]; };
struct Rng { u64 state; u64 mult; u64 add; };
extern struct Table data_020b59c4;
extern struct Rng data_02102b84;
extern const char data_020c5bc8[];
extern const char data_020c5be8[];
extern int OS_SPrintf(char *, const char *, ...);

void func_0201a990(int id, char *out) {
    struct Table table = data_020b59c4;
    if (id == 14) {
        data_02102b84.state = data_02102b84.mult * data_02102b84.state + data_02102b84.add;
        OS_SPrintf(out, data_020c5bc8, table.a[id - 10], (unsigned int)(((u64)(unsigned int)(data_02102b84.state >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(out, data_020c5be8, table.a[id - 10]);
    }
}
