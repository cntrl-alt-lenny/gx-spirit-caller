/* func_020536d0: store a 43-bit id in the node. The high 11 bits go into the
 * low field of the flag word, the low 32 bits into the second word.
 * Counterpart of the getter func_02053728. */
typedef struct {
    int flags;
    int idLow;
} Node;

extern int func_02053748(int *a0, int a1, int a2, int a3);

void func_020536d0(Node *node, unsigned long long id) {
    func_02053748(&node->flags, (int)(id >> 32), 0, 0x7ff);
    node->idLow = (int)id;
}
