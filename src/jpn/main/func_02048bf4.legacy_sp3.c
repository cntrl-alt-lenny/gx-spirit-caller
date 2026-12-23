typedef unsigned char u8;
typedef struct { int key, field4, source; } Entry;
typedef struct { int id; char pad[0xa8]; } Item;
typedef struct { int state, count, status; Item *items; } Request;
typedef struct { char pad[0x108]; int x108; } Conn;
typedef struct { int x0,x4,x8,xc; } Status;
typedef void (*StatusCb)(Conn **pp, Status *st, void *user);
typedef struct { int mode; void **conn; char pad[0x14]; u8 index, changed, phase; } State;
extern State *data_0219dba0;
extern int func_02048094(void);
extern void func_020485a8(void **obj, Request *req, int index);
extern int func_0204880c(int value);
extern int func_02048950(int a);
extern int func_02048a94(void *arr, int count, int target);
extern int func_02049118(int index);
/* Assembly thunk forwards the entry and output pointer to func_02053308. */
extern void func_02052d68(int context, void *entry, void *out);
extern void func_02052d80(void *self, int a1);
extern int func_02052e90(int context, Entry *request);
extern void func_02053560(int a0);
extern int func_020535dc(int a0);
extern int func_020555e0(void **self, int key);
extern int func_020556c4(void **a0, int a1, int *out);
extern int func_02055744(void **self, int index, void *out);
extern int func_02055888(void **self, int *out);
extern int func_02055ce4(Conn **pp,int a1,int a2,int a3,int a4,int a5,int a6,int a7,StatusCb cb,void *user);
void func_02048bf4(Entry *entries, int count) {
    int n;
    int i;
    struct { int words[6]; } small;
    struct { int key; char pad[0x20c]; } item;
    int j;
    int key;
    if (data_0219dba0->phase == 0) {
        func_0204880c(func_02055888(data_0219dba0->conn, &n));
        for (i=0; i<n; i++) {
            func_0204880c(func_02055744(data_0219dba0->conn,i,&item));
            for (j=0; j<count; j++) {
                if (item.key == func_02049118(j)) {
                    int offset = j * 12;
                    if (!func_020535dc((int)entries + offset)) {
                        void *slot = (char *)entries + offset;
                        func_02052d80(slot,item.key);
                        func_02053560((int)slot);
                        data_0219dba0->changed=1;
                    }
                    break;
                }
            }
            if (j==count) {
                func_0204880c(func_020555e0(data_0219dba0->conn,item.key));
                n--;
                i--;
            }
        }
        data_0219dba0->phase=1;
    }
    while (data_0219dba0->index < count) {
        key=func_02049118(data_0219dba0->index);
        if (key != 0) {
            if (!func_02048a94(entries,data_0219dba0->index,key)) {
                func_0204880c(func_020556c4(data_0219dba0->conn,key,&i));
                if (i == -1) func_02048950(key);
            }
        } else {
            if (func_02052e90(func_02048094(),&entries[data_0219dba0->index]) == -1) {
                func_02052d68(func_02048094(),&entries[data_0219dba0->index],&small);
                {
                    State *state = data_0219dba0;
                    func_02055ce4((Conn **)state->conn,0,0,0,0,(int)&small,0,0,(StatusCb)func_020485a8,(void *)state->index);
                }
                data_0219dba0->phase=2;
                return;
            }
        }
        data_0219dba0->index++;
    }
}







