/* func_0203f650: return !memcmp(a0, data_020fe464, 8). legacy_sp3 tier (1.2/sp4). */
extern char data_020fe464[];
extern int memcmp(int left, void *right, int count);
int func_0203f650(int a0){
    return memcmp(a0, data_020fe464, 8) == 0;
}
