extern int parse_record(int a0);

int mustget_change_cipher_spec_and_finished(int a0) {
    if (parse_record(a0) != 7) {
        return 1;
    }
    return (parse_record(a0) != 6) ? 1 : 0;
}
