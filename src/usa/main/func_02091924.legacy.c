/* The copies through f80 and f04 are needed: the original stores, then reloads. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void func_02091ea0(void);
extern struct Node *OSi_RemoveLinkFromQueue(void *);

typedef struct Node {
    char _pad00[0x64];
    int  f64;   /* +0x64 */
    char _pad68[0x78 - 0x68];
    int  f78;   /* +0x78 */
    int  f7c;   /* +0x7c */
    int  f80;   /* +0x80 */
} Node;

typedef struct Container {
    void *head;   /* +0x00 */
    void *f04;    /* +0x04 */
} Container;

void func_02091924(Container *c)
{
    int irq = OS_DisableIrq();
    if (c->head != 0) {
        while (c->head != 0) {
            Node *n = OSi_RemoveLinkFromQueue(c);
            n->f64 = 1;
            n->f78 = 0;
            n->f80 = 0;
            n->f7c = n->f80;
        }
        c->f04 = 0;
        c->head = c->f04;
        func_02091ea0();
    }
    OS_RestoreIrq(irq);
}
