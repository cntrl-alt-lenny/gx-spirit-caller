/* func_02065e78: linear search; for i in [0,count) compare key against
 * func_020540d0(g,i); on match tail-call func_02053eb4(g,i). count via
 * func_02054140(g); guard count<=0.
 *
 *   n=func_02054140(*g); if(n<=0) return;
 *   for(i=0;;){ if(key==func_020540d0(*g,i)) { func_02053eb4(*g,i); return; }
 *              if(++i>=func_02054140(*g)) return; }
 */

extern void *data_0219e968;
extern void  func_02053eb4(void *g, int i);
extern int   func_020540d0(void *g, int i);
extern int   func_02054140(void *g);

void func_02065e78(int key) {
    int i = 0;

    if (func_02054140(data_0219e968) <= 0) return;
    do {
        if (key == func_020540d0(data_0219e968, i)) {
            func_02053eb4(data_0219e968, i);
            return;
        }
        i++;
    } while (i < func_02054140(data_0219e968));
}
