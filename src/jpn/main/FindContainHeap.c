#include <nnsys/fnd.h>

extern char *FindContainHeap(char *node, void *key);
struct N_207d29c {
    char _pad[0x18];
    unsigned int lo; /* +0x18 */
    unsigned int hi; /* +0x1c */
};

char *FindContainHeap(char *node, void *key) {
    void *k;
    char *root;
    char *c;
    struct N_207d29c *n;

    k = key;
    root = node;
    c = NNS_FndGetNextListObject(node, 0);
    while (c != 0) {
        n = (struct N_207d29c *)c;
        if (n->lo <= (unsigned int)k && (unsigned int)k < n->hi) {
            char *r = FindContainHeap(c + 0xc, k);

            if (r == 0) {
                r = c;
            }
            return r;
        }
        c = NNS_FndGetNextListObject(root, c);
    }
    return 0;
}
