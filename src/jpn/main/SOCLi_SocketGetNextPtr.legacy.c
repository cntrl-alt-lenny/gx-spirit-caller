struct s_0206e504_node {
    char _pad_00[0x7c];
    struct s_0206e504_node *next;
};

void *SOCLi_SocketGetNextPtr(struct s_0206e504_node **self, struct s_0206e504_node *target) {
    struct s_0206e504_node *cur = *self;
    void *link = self;

    if (cur == 0) {
        goto notfound;
    }
    while (1) {
        if (cur == target) {
            return link;
        }
        link = &cur->next;
        cur = cur->next;
        if (cur == 0) {
            goto notfound;
        }
    }

notfound:
    return 0;
}
