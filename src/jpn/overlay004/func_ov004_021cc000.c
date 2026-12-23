typedef unsigned short u16;
struct S12_02052e30 { int w0,w1,w2; };
struct S02052e30 { unsigned char pad_00[4]; struct S12_02052e30 sub; unsigned char pad_10[12]; int field_1c; };
typedef struct { struct S12_02052e30 base; char pad[4]; unsigned char mode; char name[21]; unsigned char flag; char name2[25]; u16 a,b; int c,d,e; unsigned char f,g,h,pad2; } Record;
typedef struct {u16 cmd; char bytes[84];} Packet;
typedef struct {u16 cmd,a,b; char name[20];} Small;
extern char data_ov004_0220b2a0[];
struct Mode { unsigned char mode:3; unsigned char rest:5; }; extern unsigned char data_02104e6c[];
extern char data_0210586c[];
extern char data_021058a9[],data_0210596d[];
extern struct S02052e30 data_02105a90;
extern char *func_020aadcc(char *dst,const char *src,unsigned int n);
extern char *func_020aad04(char *dst,const char *src);
extern void func_02052dbc(struct S02052e30 *a,struct S12_02052e30 *b);
extern void func_020943b0(int unused0,int unused1,int unused2);
extern void func_02094688(const void *src,void *dst,unsigned int size);
extern int func_0201ccc8(int a0,unsigned short *a1,int a2);
int func_ov004_021cc000(int value) {
    Packet packet;
    Record record;
    Small small;
    char name[20];
    if (*(int *)(data_ov004_0220b2a0+0x44)) {
        func_020aadcc(name,data_021058a9,16);
        small.cmd=value;
        small.a=*(u16 *)(data_0210586c+0x52);
        small.b=((struct Mode *)(data_02104e6c+0xa3c))->mode;
        func_020943b0((int)name,(int)small.name,20);
        func_0201ccc8(2,&small.cmd,26);
    } else {
        packet.cmd=value;
        func_02052dbc(&data_02105a90,&record.base);
        record.a=*(u16 *)(data_0210586c+0x52);
        record.b=*(u16 *)(data_0210586c+0x58);
        record.mode=((struct Mode *)(data_02104e6c+0xa3c))->mode;
        func_020aad04(record.name,data_021058a9);
        record.flag=data_02104e6c[0xb00];
        func_020aad04(record.name2,data_0210596d);
        record.c=*(int *)(data_02104e6c+0xa64);
        record.f = record.g = record.h = 0;
        record.d=1;
        record.e=0;
        func_02094688(&record,packet.bytes,84);
        func_0201ccc8(2,&packet.cmd,86);
    }
    return 1;
}
