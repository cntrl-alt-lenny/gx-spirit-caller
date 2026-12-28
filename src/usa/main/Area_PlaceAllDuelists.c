/* Area_PlaceAllDuelists: two counted loops calling a helper.
 *   GetSystemWork() (discarded);
 *   for (i = 0; i < 5;  i++) Area_PlaceDuelists(i + 1);
 *   for (i = 0; i < 16; i++) Area_PlaceDuelists(i + 0x11);
 */
struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern void Area_PlaceDuelists(int area);

void Area_PlaceAllDuelists(void) {
    int i;

    GetSystemWork();
    for (i = 0; i < 5; i++) {
        Area_PlaceDuelists(i + 1);
    }
    for (i = 0; i < 16; i++) {
        Area_PlaceDuelists(i + 0x11);
    }
}
