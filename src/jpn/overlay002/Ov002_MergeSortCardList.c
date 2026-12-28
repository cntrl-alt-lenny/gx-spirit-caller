#include "../game/ov002_list_view.h"

void Ov002_MergeSortCardList(Ov002ListView *list, int lo, int hi) {
    int mid, i, leftIndex, leftCount, output;
    Ov002SortEntry *entries, *left;

    if (lo >= hi) {
        return;
    }
    mid = (lo + hi) >> 1;
    Ov002_MergeSortCardList(list, lo, mid);
    Ov002_MergeSortCardList(list, mid + 1, hi);
    leftCount = 0;
    for (i = lo; i <= (lo + hi) >> 1; i++) {
        list->scratch[leftCount++].word = list->entries[i].word;
    }
    i = mid + 1;
    leftIndex = 0;
    output = lo;
    while (i <= hi && leftIndex < leftCount) {
        entries = list->entries;
        left = list->scratch;
        if (left[leftIndex].key <= entries[i].key) {
            entries[output++].word = left[leftIndex++].word;
        } else {
            entries[output++].word = entries[i++].word;
        }
    }
    while (leftIndex < leftCount) {
        list->entries[output++].word = list->scratch[leftIndex++].word;
    }
}
