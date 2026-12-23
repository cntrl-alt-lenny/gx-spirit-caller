typedef struct {
    char unk00[0x28];
    int base;
} Stream_021fde80;

extern void func_0209cb68(unsigned int a, int b, int c, int d, int e, int f, int g);
extern void func_ov004_021fde70(void);

int func_ov004_021fde80(Stream_021fde80 *stream, int dst, int offset, int len)
{
    func_0209cb68(-1, offset + stream->base, dst, len, (int)func_ov004_021fde70, (int)stream, 1);
    return 6;
}
