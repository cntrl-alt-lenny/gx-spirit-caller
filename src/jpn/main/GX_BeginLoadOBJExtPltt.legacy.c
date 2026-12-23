extern int data_021a6244;
extern int data_021a6248;
extern int func_0208ce14(void);

void GX_BeginLoadOBJExtPltt(void)
{
    int r = func_0208ce14();
    data_021a6248 = r;
    switch (r) {
    case 0:
        return;
    case 0x40:
        data_021a6244 = 0x06894000;
        return;
    case 0x20:
        data_021a6244 = 0x06890000;
        return;
    }
}
