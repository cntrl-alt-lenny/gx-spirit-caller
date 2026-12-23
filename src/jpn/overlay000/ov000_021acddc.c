/* func_ov000_021acddc: zero-fill state + install 2 function pointers. */

extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern char data_ov000_021c74e4[];
extern void func_ov000_021ad580(void);
extern void func_ov000_021acfa4(void);

typedef struct {
    char _pad_00[0x1a4];
    void (*fn_1a4)(void);          /* +0x1a4 */
    void (*fn_1a8)(void);          /* +0x1a8 */
} state_021c758c_t;

extern state_021c758c_t data_ov000_021c74ac;

void func_ov000_021acddc(void) {
    Fill32(0, data_ov000_021c74e4, 0x27c);
    data_ov000_021c74ac.fn_1a4 = func_ov000_021ad580;
    data_ov000_021c74ac.fn_1a8 = func_ov000_021acfa4;
}
