/* func_0203309c — branch dispatch wrapper, returns 0/1 */

extern int  func_02053114(void *a);
extern void func_02052c38(void *a);
extern void func_02052ff4(void *a);
extern void func_02053158(void *a, void *b);

int func_0203309c(void *a, void *b)
{
    if (func_02053114(a)) {
        func_02052c38(a);
        return 0;
    }
    func_02053158(a, b);
    func_02052ff4(a);
    func_02052c38(a);
    return 1;
}
