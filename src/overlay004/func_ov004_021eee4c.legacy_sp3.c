typedef struct {
    unsigned char unk_00[8];
    unsigned char fields[4][3];
} Data02293bbc;

extern Data02293bbc *data_ov004_02293bbc;
extern void func_ov004_021ef054(void);

void func_ov004_021eee4c(void)
{
    unsigned char *p;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        p = data_ov004_02293bbc->fields[i];
        for (j = 0; j < 3; j++) {
            if (p[j] != '0' && p[j] != ' ' && p[j] != 0)
                break;
            p[j] = j == 2 ? '0' : ' ';
        }
    }
    func_ov004_021ef054();
}
