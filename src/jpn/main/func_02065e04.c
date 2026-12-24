/* func_02065e04: linear search; for i in [0,count) compare key against
 * DArray_GetItem(g,i); on match tail-call func_02053e40(g,i). count via
 * DArray_GetCount(g); guard count<=0.
 *
 *   n=DArray_GetCount(*g); if(n<=0) return;
 *   for(i=0;;){ if(key==DArray_GetItem(*g,i)) { func_02053e40(*g,i); return; }
 *              if(++i>=DArray_GetCount(*g)) return; }
 */

extern void *data_0219e888;
extern void  func_02053e40(void *g, int i);
extern int   DArray_GetItem(void *g, int i);
extern int   DArray_GetCount(void *g);

void func_02065e04(int key) {
    int i = 0;

    if (DArray_GetCount(data_0219e888) <= 0) return;
    do {
        if (key == DArray_GetItem(data_0219e888, i)) {
            func_02053e40(data_0219e888, i);
            return;
        }
        i++;
    } while (i < DArray_GetCount(data_0219e888));
}
