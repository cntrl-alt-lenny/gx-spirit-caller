/* One 12-byte slot per registered id (100..253); each field of the slot
 * array has its own symbol, indexed by the same byte offset. (An array of
 * structs compiles the same but refers to the first symbol only.) */
#include <runtime/string.h>
#include <runtime/string_compare.h>

extern unsigned char data_0219dbd4[]; /* id */
extern unsigned char data_0219dbd5[]; /* value is an int */
extern unsigned char data_0219dbd6[];
extern unsigned char data_0219dbd8[]; /* name */
extern unsigned char data_0219dbdc[]; /* value */
extern void Dwc_FreeMemory(int a, void *b, int c);
extern void *func_0204547c(int arg0, int arg1);
extern int func_0204b35c(void);
extern void DwcMatch_Fail(int kind, int detail);
extern void func_020677dc(int idx, int val);
extern int func_020aace8(const char *s);

int func_02051a9c(unsigned int id, const char *s, int value) {
    int off;
    if (s == 0 || value == 0) return 0;
    if (id >= 100 && data_0219dbd4[(id - 100) * 12] != 0) {
        if (*(char **)(data_0219dbd8 + (id - 100) * 12) != 0 &&
            strcmp(*(unsigned char **)(data_0219dbd8 + (id - 100) * 12), (const unsigned char *)s) != 0) return 0;
    } else {
        id = func_0204b35c();
        if (id == 0) return 0;
    }
    off = (id - 100) * 12;
    *(unsigned char *)((int)data_0219dbd4 + off) = id;
    data_0219dbd5[off] = 1;
    *(unsigned short *)((int)data_0219dbd6 + off) = 0;
    if (*(void **)(data_0219dbd8 + off) != 0)
        Dwc_FreeMemory(4, *(void **)(data_0219dbd8 + off), 0);
    *(void **)(data_0219dbd8 + off) = func_0204547c(4, func_020aace8(s) + 1);
    if (*(char **)(data_0219dbd8 + off) == 0) {
        DwcMatch_Fail(9, -0x13881);
        return 0;
    }
    strcpy(*(char **)(data_0219dbd8 + off), s);
    *(int *)(data_0219dbdc + off) = value;
    func_020677dc(id, *(int *)((int)data_0219dbd8 + off));
    return id;
}
