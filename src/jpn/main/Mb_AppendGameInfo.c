/* Mb_AppendGameInfo: linked-list tail insertion. "next-ahead" loop form
 * (keep `next` one step ahead of `cur`) makes mwcc emit the orig's
 * `mov cur,next; ldr next,[next,#offset]; cmp; bne` walk.
 */

typedef struct node_020a333c {
    char                  _pad[0x4bc];
    struct node_020a333c *next;
} node_020a333c_t;

extern node_020a333c_t *data_021a9770;

void Mb_AppendGameInfo(node_020a333c_t *node) {
    node_020a333c_t *cur = data_021a9770;
    if (cur == 0) {
        data_021a9770 = node;
    } else {
        node_020a333c_t *next = cur->next;
        while (next != 0) {
            cur = next;
            next = next->next;
        }
        cur->next = node;
    }
    node->next = 0;
}
