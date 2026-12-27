/* FS_RegisterArchiveName: insert-if-absent into an intrusive singly-linked list
 * rooted at data_021a8308 (append at tail), updating the sibling
 * data_021a830c control block only on the first-ever insert.
 */

#include <nitro/os_irq.h>

typedef struct node {
    int f_0;
    struct node *f_4;
    struct node *f_8;
    char _pad_c[0x1c - 0xc];
    int f_1c;
} node_t;

typedef struct {
    node_t *f_0;
    unsigned short f_4;
    unsigned short f_6;
    int f_8;
} list_ctl_t;

extern node_t *data_021a8308;
extern list_ctl_t data_021a830c;
extern int FS_FindArchive(const char *name, int length);
extern int FSi_GetPackedName(const char *name, int length);

int FS_RegisterArchiveName(node_t *archive, const char *name, int length) {
    int result = 0;
    int saved = OS_DisableIrq();
    if (FS_FindArchive(name, length) == 0) {
        node_t *head = data_021a8308;
        if (head == 0) {
            data_021a8308 = archive;
            data_021a830c.f_0 = archive;
            data_021a830c.f_8 = 0;
            data_021a830c.f_6 = 0;
            data_021a830c.f_4 = 0;
        } else {
            node_t *cur = head;
            node_t *next = head->f_4;
            if (next != 0) {
                do {
                    cur = next;
                    next = cur->f_4;
                } while (next != 0);
            }
            cur->f_4 = archive;
            archive->f_8 = cur;
        }
        archive->f_0 = FSi_GetPackedName(name, length);
        result = 1;
        archive->f_1c = archive->f_1c | 1;
    }
    OS_RestoreIrq(saved);
    return result;
}
