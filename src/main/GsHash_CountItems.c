/* GsHash_CountItems: NULL-assert (warns, falls through), then a SECOND
 * null-check returning 0; accumulate DArray_GetCount(items[i]) over the
 * array. total=0 is hoisted above the assert and reused as its r2=0
 * literal (mov r2,r4). items at +0, count at +0x4. */

extern char gGsHashTableAssertText[];   /* -> r0 */
extern char gGsHashFileName[];   /* -> r1 */
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int  DArray_GetCount(void *array);

typedef struct {
    void **items;   /* +0x00 */
    int    count;   /* +0x04 */
} List02054614;

int GsHash_CountItems(List02054614 *p) {
    int total = 0;
    int i;

    if (p == 0) Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x61);
    if (p == 0) return 0;

    for (i = 0; i < p->count; i++)
        total += DArray_GetCount(p->items[i]);

    return total;
}
