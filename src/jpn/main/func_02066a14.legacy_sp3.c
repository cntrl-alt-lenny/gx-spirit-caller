extern void GsReport_AppendGroupValues(int a, int b, int mode, int len, unsigned char *s);

void func_02066a14(int a, int b, int l1, unsigned char *s1, int l2, unsigned char *s2, int l3,
                   unsigned char *s3) {
    GsReport_AppendGroupValues(a, b, 0, l1, s1);
    GsReport_AppendGroupValues(a, b, 1, l2, s2);
    GsReport_AppendGroupValues(a, b, 2, l3, s3);
}
