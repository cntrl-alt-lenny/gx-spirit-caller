#include "../game/ov006_tables.h"

RecipePageKind gOv006_RecipePageKinds[7] = {
    { SHOWS_OWN, 1106 },   /* RECIPES_TO_SAVE: "Save Recipe" */
    { SHOWS_BOTH, 1107 },   /* RECIPES_TO_READ: "Read Recipe" */
    { SHOWS_OWN, 1108 },   /* RECIPES_TO_DELETE: "Delete Recipe" */
    { SHOWS_OWN, 1109 },   /* RECIPES_TO_RENAME: "Change Recipe Name" */
    { SHOWS_BOTH, 1110 },   /* RECIPES_TO_VIEW: "Recipe Viewer" */
    { SHOWS_OWN, 1111 },   /* RECIPES_TO_SEND: "Send Recipe" */
    { SHOWS_OWN, 1112 },   /* RECIPES_RECEIVED: "Receive Recipe" */
};
