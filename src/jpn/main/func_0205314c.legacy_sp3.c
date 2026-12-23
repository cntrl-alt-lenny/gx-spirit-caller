typedef struct {
    unsigned int f_0;
    unsigned int f_4;
} obj_t;
typedef struct {
    unsigned long long a;
    unsigned long long b;
    int valid;
} Ids;
extern void func_02044c10(Ids *out);
extern unsigned long long func_020536b4(obj_t *p);
int func_0205314c(obj_t *p) {
    Ids ids;
    func_02044c10(&ids);
    if (ids.valid) {
        return ids.a == func_020536b4(p);
    } else {
        return ids.b == func_020536b4(p);
    }
}
