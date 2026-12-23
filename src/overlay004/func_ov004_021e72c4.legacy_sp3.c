typedef struct {
    unsigned char pad_00[0x58];
    int unk_58;
    int unk_5c;
} Struct_ov004_02293b20;

extern Struct_ov004_02293b20 *data_ov004_02293b20;
extern void func_ov004_021fe484(int a);
extern void func_ov004_02200acc(int a, void (*callback)(void));
extern void func_ov004_021e624c(void);

void func_ov004_021e72c4(void) {
    func_ov004_021fe484(data_ov004_02293b20->unk_58);
    func_ov004_02200acc(data_ov004_02293b20->unk_5c, func_ov004_021e624c);
}
