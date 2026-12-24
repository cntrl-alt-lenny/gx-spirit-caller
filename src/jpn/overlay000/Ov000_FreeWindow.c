/* Frees the pictures of the window, and the texts of a menu that was not drawn. */
#include "../game/ov000_story.h"

void Ov000_FreeWindow(void) {
    void *frameFile = gOv000_Story.window.frameFile;
    StoryWindow *window = &data_ov000_021c74e4;

    if (frameFile != 0) {
        Task_InvokeLocked(window->frameFile);
    }
    if (window->barFile != 0) {
        Task_InvokeLocked(window->barFile);
    }
    if (window->heading != 0) {
        Task_InvokeLocked(window->heading);
    }
    if (window->choices != 0) {
        Task_InvokeLocked(window->choices);
    }
}
