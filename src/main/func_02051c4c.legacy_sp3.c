/* One 12-byte slot per registered id (100..253); each field of the slot
 * array has its own symbol, indexed by the same byte offset. (An array of
 * structs compiles the same but refers to the first symbol only.) */
#include <runtime/string.h>
#include <runtime/string_compare.h>

extern unsigned char data_0219dcb4[]; /* id */
extern unsigned char data_0219dcb5[]; /* value is an int */
extern unsigned char data_0219dcb6[];
extern unsigned char data_0219dcb8[]; /* name */
extern unsigned char data_0219dcbc[]; /* value */
extern void Dwc_FreeMemory(int a, void *b, int c);
extern void *func_020454cc(int arg0, int arg1);
extern int func_0204b3d0(void);
extern void DwcMatch_Fail(int kind, int detail);
extern void func_02067850(int idx, int val);
extern int func_020aaddc(const char *s);

int func_02051c4c(unsigned int id, const char *s, int value) {
    int off;
    if (s == 0 || value == 0) return 0;
    if (id >= 100 && data_0219dcb4[(id - 100) * 12] != 0) {
        if (*(char **)(data_0219dcb8 + (id - 100) * 12) != 0 &&
            strcmp(*(unsigned char **)(data_0219dcb8 + (id - 100) * 12), (const unsigned char *)s) != 0) return 0;
    } else {
        id = func_0204b3d0();
        if (id == 0) return 0;
    }
    off = (id - 100) * 12;
    *(unsigned char *)((int)data_0219dcb4 + off) = id;
    data_0219dcb5[off] = 0;
    *(unsigned short *)((int)data_0219dcb6 + off) = 0;
    if (*(void **)(data_0219dcb8 + off) != 0)
        Dwc_FreeMemory(4, *(void **)(data_0219dcb8 + off), 0);
    *(void **)(data_0219dcb8 + off) = func_020454cc(4, func_020aaddc(s) + 1);
    if (*(char **)(data_0219dcb8 + off) == 0) {
        DwcMatch_Fail(9, -0x13881);
        return 0;
    }
    strcpy(*(char **)(data_0219dcb8 + off), s);
    *(int *)(data_0219dcbc + off) = value;
    func_02067850(id, *(int *)((int)data_0219dcb8 + off));
    return id;
}
