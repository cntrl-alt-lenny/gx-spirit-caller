extern int func_0208ce38(void);
extern int data_021a6254;
extern int data_021a6250;
extern int data_021a624c;

void GX_BeginLoadBGExtPltt(void)
{
    int r = func_0208ce38();
    data_021a6254 = r;
    switch (r) {
    case 0:
        return;
    case 0x10:
        data_021a6250 = 0x06880000;
        data_021a624c = 0;
        return;
    case 0x40:
        data_021a6250 = 0x06894000;
        data_021a624c = 0x4000;
        return;
    case 0x20:
    case 0x60:
        data_021a6250 = 0x06890000;
        data_021a624c = 0;
        return;
    }
}
