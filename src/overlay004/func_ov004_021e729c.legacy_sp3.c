typedef struct {
    unsigned char unk_00[0x66];
    unsigned char unk_66;
} Ov004Data_02293b20;

extern Ov004Data_02293b20 *data_ov004_02293b20;

void func_ov004_021e729c(unsigned char value)
{
    data_ov004_02293b20->unk_66 = value;
}
