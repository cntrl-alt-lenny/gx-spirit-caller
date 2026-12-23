extern unsigned int func_0202b08c(int id);
extern unsigned int func_0202b678(int id);
extern int func_0202bacc(int a);
extern int func_ov006_021b833c(void *self, int idx, int mode);
extern int data_020b4674;
typedef struct { unsigned short id; unsigned char flag; unsigned char pad; } Entry;
int func_ov006_021b7cb0(char *self, int mode)
{
    int i;
    int count;
    int count2;
    int total;
    unsigned int id;
    int j;
    Entry *out;
    int accept;
    for (i = 0; i < 5; i++) func_ov006_021b833c(self, i, 0);
    total = data_020b4674;
    count = 0;
    count2 = 0;
    j = 1;
    if (j < total) {
    out = (Entry *)(self + 0x62a0);
    do {
        id = func_0202b08c(j);
        if (mode == 0) accept = func_0202bacc(id) != 0;
        else accept = mode == func_0202b678(id);
        if (accept) {
            out->id = id;
            out->flag = 1;
            count2++;
            out++;
            count++;
        }
        j++;
    } while (j < total);
    }
    *(unsigned short *)(self + 0x8160) = count;
    *(unsigned short *)(self + 0x816a) = count2;
    return 1;
}





