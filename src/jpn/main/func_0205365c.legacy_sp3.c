/* func_0205365c: store a 43-bit id in the node. The high 11 bits go into the
 * low field of the flag word, the low 32 bits into the second word.
 * Counterpart of the getter func_020536b4. */
typedef struct {
    int flags;
    int idLow;
} Node;

extern int func_020536d4(int *a0, int a1, int a2, int a3);

void func_0205365c(Node *node, unsigned long long id) {
    func_020536d4(&node->flags, (int)(id >> 32), 0, 0x7ff);
    node->idLow = (int)id;
}
