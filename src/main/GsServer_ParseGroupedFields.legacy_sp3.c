#include "runtime/intrinsics.h"
#include <runtime/stdio.h>

typedef struct { char _0[0x18]; int table; } rec_02068b54_t;
extern void GsServer_SetStringField(rec_02068b54_t *rec, void *name, void *value);
extern int GsServerList_CStringSize(signed char *s, int n);
extern int func_020aaddc(const char *s);
extern const char data_02101d54[];
typedef struct { unsigned char a, b; } BytePair;

void GsServer_ParseGroupedFields(rec_02068b54_t *rec, signed char *p, int n) {
    int len;
    signed char *key;
    signed char *names;
    int group, count, row, col;
    union { unsigned short value; BytePair bytes; } h;
    char buf[128];
    while (*p) {
        len = GsServerList_CStringSize(p,n);
        if (len < 0) return;
        key = p;
        n -= len;
        p += len;
        len = GsServerList_CStringSize(p,n);
        if (len < 0) return;
        {
            signed char *value = p;
            p += len;
            n -= len;
            GsServer_SetStringField(rec, key, value);
        }
    }
    p++;
    n--;
    for (group=0; group<2; group++) {
        if (n<2) return;
        __memcpy(&h,p,2);
        p += 2;
        names = p;
        h.value = ((h.value >> 8) & 0xff) | ((h.value << 8) & 0xff00);
        count=0;
        n -= 2;
        while (*p) {
            len=GsServerList_CStringSize(p,n);
            if (len<0) return;
            if (len>100) return;
            p+=len;
            n-=len;
            count++;
        }
        p++;
        n--;
        for(row=0;row<h.value;row++) {
            key=names;
            for(col=0;col<count;col++) {
                len=GsServerList_CStringSize(p,n);
                if(len<0) return;
                sprintf(buf,data_02101d54,key,row);
                GsServer_SetStringField(rec,buf,p);
                p+=len;
                n-=len;
                key+=func_020aaddc((const char *)key)+1;
            }
        }
    }
}











