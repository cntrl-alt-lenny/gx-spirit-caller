typedef unsigned char u8;
typedef struct { int words[3]; } Entry;
typedef struct { char pad[0x14]; int count; Entry *entries; } State;
typedef struct { int state; int id; char pad[0x86]; u8 name[1]; } Request;
extern State *data_0219dba0;
extern int func_02048094(void);
extern int func_02048984(Entry *table, int count, int key);
extern void func_02048f38(int index);
extern void func_02052d68(int context, void *entry, char *out);
extern void func_02052d80(void *self, int a1);
extern int func_02052e90(int context, void *entry);
extern void func_02053560(void *p);
extern int func_020535d0(void *p);
extern int func_020535dc(void *p);
extern int func_020aae4c(const u8 *a, const u8 *b);
void func_020482a0(void *obj, Request *req) {
    int i;
    int found = 0;
    int ok = 1;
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
                    func_02052d80((char *)data_0219dba0->entries + offset, req->id);
                    func_02053560((char *)data_0219dba0->entries + offset);
                    found = 1;
                }
            } else if (func_020535d0((char *)data_0219dba0->entries + offset) == 3 || func_020535d0((char *)data_0219dba0->entries + offset) == 2) {
                if (func_020535dc((char *)data_0219dba0->entries + offset) == 1) {
                    ok = 0;
                } else {
                    id = req->id;
                    if (id == func_02052e90(func_02048094(), (char *)data_0219dba0->entries + offset)) {
                        func_02052d80((char *)data_0219dba0->entries + offset, id);
                        func_02053560((char *)data_0219dba0->entries + offset);
                        found = 1;
                    }
                }
            }
            i++;
            offset += 12;
        } while (i < data_0219dba0->count);
    }
    if (found == 0) return;
    {
        int r = func_02048984(data_0219dba0->entries, data_0219dba0->count, req->id);
        if (ok) func_02048f38(r);
    }
    *((char *)data_0219dba0 + 0x1d) = 1;
}
