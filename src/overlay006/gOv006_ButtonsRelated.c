#include "game/ov006_tables.h"

/* Deck building and deck tuning, while LIST_RELATED is on the page. */
ButtonSprite gOv006_ButtonsRelated[LIST_BUTTONS] = {
    { 231, 167, 3, 2, 0, 16, 17 },   /* BUTTON_BACK */
    {   0,   1, 3, 2, 0,  0,  1 },   /* BUTTON_RECIPES */
    {  31,   1, 3, 2, 0,  2,  3 },   /* BUTTON_VIEW */
    {  62,   1, 3, 2, 0,  4,  5 },   /* BUTTON_SORT */
    {  84,   1, 3, 2, 0,  6,  7 },   /* BUTTON_JUMP */
    { 227,   0, 2, 0, 0, 31, 32 },   /* BUTTON_MORE_TEXT */
    { 105,  11, 3, 2, 0,  8,  9 },   /* BUTTON_CLEAR_FILTERS */
    { 126,  11, 3, 2, 0, 10, 11 },   /* BUTTON_FILTER_FRAME */
    { 144,  11, 3, 2, 0, 10, 11 },   /* BUTTON_FILTER_LEVEL */
    { 162,  11, 3, 2, 0, 12, 13 },   /* BUTTON_FILTER_ATTRIBUTE */
    { 181,  11, 3, 2, 0, 12, 13 },   /* BUTTON_FILTER_TYPE */
    { 200,  11, 3, 2, 0, 12, 13 },   /* BUTTON_FILTER_ICON */
    { 219,  11, 3, 2, 0, 12, 13 },   /* BUTTON_FILTER_GENRE */
    { 238,  11, 3, 2, 0, 14, 15 },   /* BUTTON_FILTER_MARK */
    {  14, 180, 3, 2, 2,  0,  0 },   /* BUTTON_FIRST_LIST */
    {  76, 180, 3, 2, 3,  0,  0 },   /* BUTTON_FIRST_LIST + 1 */
    { 126, 180, 3, 2, 5,  0,  0 },   /* BUTTON_FIRST_LIST + 2 */
    { 176, 180, 3, 2, 4,  0,  0 },   /* BUTTON_LAST_LIST */
    { 232,  72, 3, 2, 0, 33, 33 },   /* BUTTON_SCROLL_BAR */
    { 232,  72, 3, 1, 0, 24, 25 },   /* BUTTON_SCROLL_BACK */
    { 232, 146, 3, 1, 0, 26, 27 },   /* BUTTON_SCROLL_ON */
    { 233,  89, 3, 0, 0, 28, 29 },   /* BUTTON_SCROLL_THUMB */
    { 185,  39, 3, 2, 0, 18, 19 },   /* BUTTON_FIRST_RELATED */
    { 185,  71, 3, 2, 0, 18, 19 },   /* BUTTON_FIRST_RELATED + 1 */
    { 185, 103, 3, 2, 0, 18, 19 },   /* BUTTON_FIRST_RELATED + 2 */
    { 185, 135, 3, 2, 0, 18, 19 },   /* BUTTON_LAST_RELATED */
    { 208,  39, 3, 2, 0, 20, 21 },   /* BUTTON_FIRST_MARK */
    { 208,  71, 3, 2, 0, 20, 21 },   /* BUTTON_FIRST_MARK + 1 */
    { 208, 103, 3, 2, 0, 20, 21 },   /* BUTTON_FIRST_MARK + 2 */
    { 208, 135, 3, 2, 0, 20, 21 },   /* BUTTON_LAST_MARK */
    {   0,   0, 3, 0, 0,  0,  1 },   /* BUTTON_TURN_INFO */
    {   0,   0, 3, 0, 0,  2,  3 },   /* BUTTON_TURN_MODEL */
};
