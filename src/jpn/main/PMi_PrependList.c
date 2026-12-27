typedef struct node {
    char         _pad[0x8];
    struct node *next_8;
} node_t;

void PMi_PrependList(node_t **head, node_t *new_node) {
    if (head != 0) {
        new_node->next_8 = *head;
        *head = new_node;
    }
}
