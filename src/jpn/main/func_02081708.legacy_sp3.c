struct Host;
struct Src { int pad; int (*next)(const char **pos); };
struct Cur { struct Host *host; struct Src *src; int step; };

extern int func_02080714();

void func_02081708(struct Cur *cur, int x, int a2, int a3, const char *a4, const char **out)
{
    int step = cur->step;
    struct Src *src = cur->src;
    const char *pos = a4;
    int (*next)(const char **) = src->next;
    int c = next(&pos);
    while (c != 0) {
        if (c == 10) {
            break;
        }
        x += func_02080714(cur->host, src, x, a2, a3, c);
        x += step;
        c = next(&pos);
    }
    if (out != 0) {
        *out = (c == 10) ? pos : 0;
    }
}
