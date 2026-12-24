/* Card_GetPasswordPrice: p = File_Load(data_020c6a00, 4, 0);
 * idx = Card_GetIndex(a0); r = p[idx] (u16, loaded before the guard);
 * if (p) Task_InvokeLocked(p); return r. */

extern unsigned short *File_Load(void *p, int n, int m);
extern unsigned short  Card_GetIndex(int id);
extern void            Task_InvokeLocked(void *p);
extern char            data_020c6a00[];

int Card_GetPasswordPrice(int a0) {
    unsigned short *p = File_Load(data_020c6a00, 4, 0);
    int idx = Card_GetIndex(a0);
    unsigned short r = p[idx];
    if (p != 0)
        Task_InvokeLocked(p);
    return r;
}
