extern short data_020bfe8c[];
extern short data_020c1e8c[];
extern char data_ov002_022d0eb8[];
extern int data_ov002_022d0f2c[];
/* The existing definition uses (void), but its body consumes r0, r1 and r2. */
extern void func_0208b014();
extern int func_0207eea8(void *arg0, int *arg1);

void func_ov002_0229d148(void) {
    int matrix[4];
    func_0208b014(matrix, data_020bfe8c[0], data_020bfe8c[1]);
    data_ov002_022d0f2c[0] = func_0207eea8(data_ov002_022d0eb8, matrix);
    func_0208b014(matrix, data_020c1e8c[0], data_020c1e8c[1]);
    data_ov002_022d0f2c[1] = func_0207eea8(data_ov002_022d0eb8, matrix);
}
