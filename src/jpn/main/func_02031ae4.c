extern unsigned long long func_020318f8(void *node);

void func_02031ae4(int *owner, int *node) {
    unsigned long long id = func_020318f8(node);
    node[4] = (int)id;            /* +0x10 */
    node[5] = (int)(id >> 32);    /* +0x14 */
    {
        int *head = (int *)owner[12];      /* +0x30 */
        head[1] = (int)node;               /* head->f4 = node */
        node[1] = (int)&owner[12];         /* node->f4 = &owner->f30 */
        node[0] = owner[12];               /* reload owner->f30; node->f0 = head */
        owner[12] = (int)node;             /* owner->f30 = node */
    }
}
