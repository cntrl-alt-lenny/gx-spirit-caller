typedef struct {
    unsigned char language;
    unsigned char favoriteColor;
    unsigned char birthMonth;
    unsigned char birthDay;
    unsigned short nickName[10];
    unsigned short nickNameLength;
    unsigned short comment[26];
    unsigned short commentLength;
} OwnerInfo;

extern unsigned char data_ov004_02293c18;
extern void func_020939a4(unsigned char *out);
extern void func_0209448c(int value, void *dst, int size);
extern void func_020944a4(const void *src, void *dst, int size);
extern void func_ov004_021e3030(int a);
extern void func_ov004_021e3944(unsigned short *name, int a);
extern void func_ov004_021e3ac0(int a);
extern void func_ov004_021e3e68(int a);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021f6b54(void);
extern void func_ov004_021f6f38(void);
extern void func_ov004_021f6f74(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021f9e90(void (*cb)(void));

void func_ov004_021f7038(void) {
    unsigned short name[11];
    OwnerInfo info;

    data_ov004_02293c18 = 0;
    func_ov004_021f6f74();
    func_ov004_021e3e68(8);
    func_ov004_021e3ac0(2);
    func_020939a4((unsigned char *)&info);
    func_0209448c(0, name, sizeof(name));
    func_020944a4(info.nickName, name, info.nickNameLength << 1);
    func_ov004_021e3944(name, 0x28);
    func_ov004_021e3030(0);
    func_ov004_021f9e90(func_ov004_021f6b54);
    func_ov004_021f8be8(0xb);
    func_ov004_021e7958(func_ov004_021f6f38);
}
