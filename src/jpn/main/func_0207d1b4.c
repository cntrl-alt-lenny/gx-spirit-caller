extern char *func_0207cef4(char *root, char *node);
extern char *func_0207d1b4(char *node, int key);

struct N_207d29c {
    char _pad[0x18];
    unsigned int lo;   /* +0x18 */
    unsigned int hi;   /* +0x1c */
};

char *func_0207d1b4(char *node, int key)
{
    int k;
    char *root;
    char *c;
    struct N_207d29c *n;

    k = key;
    root = node;
    c = func_0207cef4(node, (char *)0);
    while (c != 0) {
        n = (struct N_207d29c *)c;
        if (n->lo <= (unsigned int)k && (unsigned int)k < n->hi) {
            char *r = func_0207d1b4(c + 0xc, k);
            if (r == 0)
                r = c;
            return r;
        }
        c = func_0207cef4(root, c);
    }
    return (char *)0;
}
