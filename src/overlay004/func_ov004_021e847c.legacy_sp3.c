typedef struct {
    int a, b, c;
} Vec3;

extern Vec3 *data_ov004_02293b58;

void func_ov004_021e847c(Vec3 *src)
{
    *data_ov004_02293b58 = *src;
}
