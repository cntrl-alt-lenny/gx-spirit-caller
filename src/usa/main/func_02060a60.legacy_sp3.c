/* The original supplies two arguments despite the C wrapper's void prototype. */
extern char *func_02060c28(char *s, char *name);
extern int func_020acd0c(const char *s);
extern int func_02060b10(int a, int b, int c);
extern void *func_0205405c(char *s, int index);
extern void func_02060590(int index, int a, int b, int c, int d);
extern char data_02101304[];
extern char data_021012d8[];
extern char data_0210130c[];
extern char *data_0219e438;

void func_02060a60(void *arg) {
    int value;
    int key;
    int index;
    int text;
    int *entry;
    value = func_020acd0c(func_02060c28(arg, data_02101304));
    key = func_020acd0c(func_02060c28(arg, data_021012d8));
    text = (int)func_02060c28(arg, data_0210130c);
    index = func_02060b10(0, key, 0);
    if (index == -1) return;
    entry = func_0205405c(data_0219e438, index);
    entry[2] = value;
    func_02060590(index, value > 0, 0, text, 0);
}
