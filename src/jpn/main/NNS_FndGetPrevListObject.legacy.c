/* NNS_FndGetPrevListObject: the object before `object` in a list, or the last one if `object` is 0. Each
 * object keeps its links `offset` bytes from its start. */
typedef struct {
    void *head, *tail;
    unsigned short count, offset;
} List;

typedef struct {
    void *prev, *next;
} Link;

void *NNS_FndGetPrevListObject(List *list, void *object) {
    if (object == 0) return list->tail;
    return ((Link *)((char *)object + list->offset))->prev;
}
