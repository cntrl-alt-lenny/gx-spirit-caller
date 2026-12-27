#include <runtime/stdio.h>
#include <runtime/string_compare.h>

struct Buffer { char *data; int size; int used; };
typedef struct { int status; int pad4; int sock; int result; int pad10[2]; struct Buffer buf; int field24; char queue[4]; } Req;
extern int func_02057a8c(int *ctx, int sock, struct Buffer *buf, int *out, int *done, char *name);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void func_020547f4(int a0,int a1,int a2);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_CopyCommandValue(char *line,char *key,char *out,int size);
extern int func_020aace8(const char *s);
extern char data_02100a84[],data_02100bd8[],data_02100bf0[],data_02100c10[],data_02100c18[],data_02100c20[],data_02100c28[],data_02100c30[],data_02100c38[],data_02100c40[],data_02100c48[];
int func_0205ce9c(int *ctx, Req *req) {
    char *base = (char *)*ctx;
    int out, done;
    char number[16], name[31], received[33], digest[33], text[256];
    unsigned char *end;
    char *data;
    int value, ret;
    if (req->status != 0x68) Assert_Fail(data_02100bf0,data_02100a84,0,0xc1);
    ret = func_02057a8c(ctx,req->sock,&req->buf,&out,&done,data_02100bd8);
    if (ret != 0) return ret;
    if (done != 0) { req->status = 0x6a; return 0; }
    end = strstr((unsigned char *)req->buf.data,(unsigned char *)data_02100c10);
    if (end != 0) {
        *end = 0;
        data = req->buf.data;
        if (strncmp((unsigned char *)data,(unsigned char *)data_02100c18,6) == 0) {
            if (Gpi_CopyCommandValue(data,data_02100c20,number,16) == 0) { req->status = 0x6a; return 0; }
            value = atol(number);
            if (Gpi_CopyCommandValue(req->buf.data,data_02100c28,name,31) == 0) { req->status = 0x6a; return 0; }
            if (Gpi_CopyCommandValue(req->buf.data,data_02100c30,received,33) == 0) { req->status = 0x6a; return 0; }
            sprintf(text,data_02100c38,base+0x177,*(int *)(base+0x1a0),value);
            func_020547f4((int)text,func_020aace8(text),(int)digest);
            if (strcmp((unsigned char *)received,(unsigned char *)digest) != 0) {
                Gpi_AppendString(ctx,(char *)req + 0x28,data_02100c40);
                Gpi_AppendString(ctx,req->queue,data_02100c10);
                req->status = 0x6a;
                return 0;
            } else {
                Gpi_AppendString(ctx,(char *)req + 0x28,data_02100c48);
                Gpi_AppendString(ctx,req->queue,data_02100c10);
                req->status = 0x69;
                req->result = value;
            }
        } else { req->status = 0x6a; return 0; }
        req->buf.used = 0;
    }
    return 0;
}


