/* func_0203f6a0: return !memcmp(a0, data_020fe544, 8). legacy_sp3 tier (1.2/sp4). */
extern char data_020fe544[];
extern int memcmp(int left, void *right, int count);
int func_0203f6a0(int a0){
    return memcmp(a0, data_020fe544, 8) == 0;
}
