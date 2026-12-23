/* Task_Invoke: minimal pass-through thunk to Task_InvokeLocked.
 *
 * Cascade target #18 (12 transitive callees, depth 3) — one of the most-called thunks in main.
 */

extern void Task_InvokeLocked(void *p);

void Task_Invoke(void *p) {
    Task_InvokeLocked(p);
}
