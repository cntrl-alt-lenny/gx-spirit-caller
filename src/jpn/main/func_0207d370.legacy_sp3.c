/* func_0207d370: build a temp record from p - 0x10, add it to the lists at
 * o + 0x24 (func_0207d90c on the second list, func_0207d438 on the first). */
typedef struct {
    int w[3];
} Tmp;
extern void func_0207d934(Tmp *t, int a);
extern void func_0207d90c(void *list, int a);
extern void func_0207d438(void *list, Tmp *t);

void func_0207d370(char *o, int p) {
    Tmp t;
    char *q = o + 0x24;
    int a = p - 0x10;

    func_0207d934(&t, a);
    func_0207d90c(q + 8, a);
    func_0207d438(q, &t);
}
