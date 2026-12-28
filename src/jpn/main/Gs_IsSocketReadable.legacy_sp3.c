/* Gs_IsSocketReadable: out-param sibling of Gs_IsSocketWritable (out is the 2nd arg). legacy_sp3
 * tier (1.2/sp4). */
extern int Gs_PollSocket(int fd, int *rd, int *wr, int *ex);
int Gs_IsSocketReadable(int a0){
    int local = 0;
    if (Gs_PollSocket(a0, &local, 0, 0) == 1) return local;
    return 0;
}
