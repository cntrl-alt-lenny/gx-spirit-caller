typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;

typedef struct {
    unsigned long long a;
    unsigned long long b;
} Ids;

extern void func_020445c0(Record *rec);
extern int func_020444d8(Ids *ids, void *arg);

int func_02044e08(Ids *ids, void *arg) {
    Record rec;
    func_020445c0(&rec);
    ids->a = ids->b;
    ids->b = rec.b;
    return func_020444d8(ids, arg) != 0;
}
