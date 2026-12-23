/* Unlinks node from a doubly linked list. */
struct N_02031afc {
    struct N_02031afc *prev; /* +0x0 */
    struct N_02031afc *next; /* +0x4 */
};
extern struct N_02031afc *data_0219adb8;

void func_02031afc(struct N_02031afc *node) {
    if (data_0219adb8 == node) {
        data_0219adb8 = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
}
