/* Ov002_ListCardsForTheFirstSarcophagus: 3-arg dispatch — `arg3 ? T1(...) : T2(...)`. */

extern void func_ov002_0224a618(int a, int b, int c);
extern void func_ov002_0224848c(int a, int b, int);

void Ov002_ListCardsForTheFirstSarcophagus(int a, int b, int c) {
    if (c != 0) {
        func_ov002_0224a618(a, b, c);
        return;
    }
    func_ov002_0224848c(a, b, c);
}
