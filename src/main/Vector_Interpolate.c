int Vector_Interpolate(int elapsed, int duration, int *start, int *target, int *out) {
    int remaining = duration - elapsed;
    out[0] = (start[0] * remaining + target[0] * elapsed) / duration;
    out[1] = (start[1] * remaining + target[1] * elapsed) / duration;
    out[2] = (start[2] * remaining + target[2] * elapsed) / duration;
    return 1;
}
