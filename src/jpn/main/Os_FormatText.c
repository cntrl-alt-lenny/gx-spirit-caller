/* Os_FormatText: thunk — `Os_FormatTextToBuffer(out, 0x7fffffff, format, args)`.
 *
 *     ldr ip, =Os_FormatTextToBuffer
 *     mov r3, r2
 *     mov r2, r1
 *     mvn r1, #0x80000000     ; r1 = ~0x80000000 = 0x7fffffff
 *     bx ip
 */

extern int Os_FormatTextToBuffer(char *out, unsigned int size, const char *format, char *args);
int Os_FormatText(char *out, const char *format, char *args) {
    return Os_FormatTextToBuffer(out, 0x7fffffff, format, args);
}
