/* data_020c35cc (36 bytes, main .rodata, cm-restock-carve-7): opaque 9-word array,
 * real ROM bytes verified via extract/eur/arm9/arm9.bin + cross-checked
 * against config/eur/arm9/relocs.txt for every relocated word (9/9
 * words are relocations to other main addresses, annotated per-word below).
 * Reader: FSi_TranslateCommand.s (opaque .word literal load); census shape=fnptr_table --
 * verified per-word below, not assumed.
 */

const unsigned int data_020c35cc[9] = {
    0x0209703c,  /* -> func_0209703c */
    0x02097004,  /* -> func_02097004 */
    0x02096f64,  /* -> func_02096f64 */
    0x02096e24,  /* -> func_02096e24 */
    0x02096c08,  /* -> func_02096c08 */
    0x02096848,  /* -> func_02096848 */
    0x020967bc,  /* -> func_020967bc */
    0x02096794,  /* -> func_02096794 */
    0x0209678c,  /* -> func_0209678c */
};
