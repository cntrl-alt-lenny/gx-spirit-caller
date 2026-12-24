/* Weekday_IsMondayToFriday: returns 1 iff `1 <= arg <= 5`, else 0. */

int Weekday_IsMondayToFriday(int x) {
    if (x >= 1 && x <= 5) return 1;
    return 0;
}
