extern int Ov002_GetListSelectionOrder(int index);

int Ov002_AiIsListCardSelected(int index) {
    return Ov002_GetListSelectionOrder(index) > 0;
}
