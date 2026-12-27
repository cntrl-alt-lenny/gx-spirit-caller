struct s_020919ac_node {
    char _pad_00[0x64];
    int flag;
    struct s_020919ac_node *next;
};

struct s_020919ac_head {
    char _pad_00[8];
    struct s_020919ac_node *first;
};

extern struct s_020919ac_head gOsThreadInfo;

struct s_020919ac_node *OS_SelectThread(void) {
    struct s_020919ac_node *n = gOsThreadInfo.first;

    goto check;
body:
    n = n->next;
check:
    if (n == 0) {
        return n;
    }
    if (n->flag == 1) {
        return n;
    }
    goto body;
}
