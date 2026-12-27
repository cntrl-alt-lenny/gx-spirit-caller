extern char gOsThreadInfo[];

typedef struct Node {
    char _pad00[0x68];
    struct Node *next;
} Node;

void OSi_RemoveThreadFromList(Node *node) {
    Node *cur;
    Node *prev = 0;

    cur = *(Node **)(gOsThreadInfo + 0x8);
    while (cur != 0 && cur != node) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == 0) {
        *(Node **)(gOsThreadInfo + 0x8) = node->next;
    } else {
        prev->next = node->next;
    }
}
