typedef unsigned char u8;
typedef struct { int words[3]; } Entry;
typedef struct { char pad[0x14]; int count; Entry *entries; } State;
typedef struct { int state; int id; char pad[0x86]; u8 name[1]; } Request;
extern State *data_0219dba0;
extern int func_02048094(void);
extern int func_02048950(int a);
/* The assembly thunk forwards r0, r1 and r2 to func_02053308. */
extern void func_02052d68(int context, void *entry, char *out);
extern void func_02052d80(void *self, int a1);
extern int func_02052e90(int context, void *entry);
/* The existing void thunk preserves the integer returned by func_02053614. */
extern int func_020535d0(void *p);
/* Existing definition takes one argument; this caller explicitly supplies r1 too. */
extern int func_020558c4(void *arg0, int id);
extern int func_020559a4(void *arg0, int id);
extern int func_020aae4c(const u8 *a, const u8 *b);
void func_0204844c(void *obj, Request *req) {
    int found = 0;
    int i;
    int offset;
    int id;
    char buf[0x15];
    if (req->state != 0) return;
    i = 0;
    if (data_0219dba0->count > 0) {
        offset = 0;
        do {
            if (func_020535d0((char *)data_0219dba0->entries + offset) == 1) {
                func_02052d68(func_02048094(), (char *)data_0219dba0->entries + offset, buf);
                if (func_020aae4c((const u8 *)buf, req->name) == 0) {
                    func_020559a4(obj, req->id);
                    func_02052d80((char *)data_0219dba0->entries + offset, req->id);
                    found = 1;
                }
            } else if (func_020535d0((char *)data_0219dba0->entries + offset) == 3 || func_020535d0((char *)data_0219dba0->entries + offset) == 2) {
                id = req->id;
                if (id == func_02052e90(func_02048094(), (char *)data_0219dba0->entries + offset)) {
                    func_020559a4(obj, id);
                    found = 1;
                }
            }
            i++;
            offset += 12;
        } while (i < data_0219dba0->count);
    }
    if (found) func_02048950(req->id);
    else func_020558c4(obj, req->id);
}
