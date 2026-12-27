/* func_02065e04: linear search; for i in [0,count) compare key against
 * DArray_GetItem(g,i); on match tail-call DArray_RemoveSlot(g,i). count via
 * DArray_GetCount(g); guard count<=0.
 *
 *   n=DArray_GetCount(*g); if(n<=0) return;
 *   for(i=0;;){ if(key==DArray_GetItem(*g,i)) { DArray_RemoveSlot(*g,i); return; }
 *              if(++i>=DArray_GetCount(*g)) return; }
 */

extern void *data_0219e888;
extern void  DArray_RemoveSlot(void *g, int i);
extern void *DArray_GetItem(void *array, int index);
extern int   DArray_GetCount(void *array);

void func_02065e04(void *key) {
    int i = 0;

    if (DArray_GetCount(data_0219e888) <= 0) return;
    do {
        if (key == DArray_GetItem(data_0219e888, i)) {
            DArray_RemoveSlot(data_0219e888, i);
            return;
        }
        i++;
    } while (i < DArray_GetCount(data_0219e888));
}
