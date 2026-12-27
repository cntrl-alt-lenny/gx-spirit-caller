extern int parse_record(int a0);

int mustget_change_cipher_spec_and_finished(int context) {
    if (parse_record(context) != 7) {
        return 1;
    }
    return (parse_record(context) != 6) ? 1 : 0;
}
