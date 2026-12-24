/* Gs_CloseSocket: twin of func_02054cf8 with func_0206ecb4 as
 * source. sp3.
 */

extern int func_0206ecb4(int);
extern int Gs_CheckSocketResult(int x, int y);

int Gs_CloseSocket(int arg0) {
    return Gs_CheckSocketResult(func_0206ecb4(arg0), -1);
}
