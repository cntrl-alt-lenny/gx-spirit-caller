typedef struct { char pad[0x3d]; unsigned char lvl; } Node;
extern char data_021a477c[];
extern char data_021a4788[];
extern Node *func_0207cef4(void *list, int z);
extern void func_0207cf0c(void *list, Node *n);
extern void func_020876a8(Node *n);
extern void func_020876e0(Node *n);

Node *func_02087634(int lvl)
{
    Node *n = func_0207cef4(data_021a477c, 0);
    if (n == 0) {
        n = func_0207cef4(data_021a4788, 0);
        if (lvl < n->lvl) {
            return 0;
        }
        func_020876a8(n);
    }
    func_0207cf0c(data_021a477c, n);
    n->lvl = lvl;
    func_020876e0(n);
    return n;
}
