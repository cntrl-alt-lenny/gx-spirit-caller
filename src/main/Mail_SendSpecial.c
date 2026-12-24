typedef struct {
    unsigned short s[12];
} Tbl_0200a26c;

extern char data_020b4794[];
extern char data_020b477c[];
extern void Mail_Add(int a, int b);

void Mail_SendSpecial(int a0) {
    Tbl_0200a26c hi = *(Tbl_0200a26c *)data_020b4794;
    Tbl_0200a26c lo = *(Tbl_0200a26c *)data_020b477c;

    Mail_Add(hi.s[a0], lo.s[a0]);
}
