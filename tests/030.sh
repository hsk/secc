set -e

cat <<'EOF' > expected
65
65
66
67
68
EOF
bash ../../test_diff.sh <<'EOF'
void* calloc();
int printf();

int main() {
    char* source = calloc(4, sizeof(char));

    source[0] = 'A';
    source[1] = 'B';
    source[2] = 'C';
    source[3] = 'D';

    int a = source[0];

    printf("%d\n", a);
    printf("%d\n", source[0]);
    printf("%d\n", source[1]);
    printf("%d\n", source[2]);
    printf("%d\n", source[3]);

    return 0;
}
EOF

cat <<'EOF' > input
abc
EOF
cat <<'EOF' > expected
4
abc
EOF
bash ../../test_diff.sh <<'EOF'
void* calloc();
int getchar();
int printf();

int read_all(char* buf) {
    int c;
    int n = 0;
    for (0; 1; 0) {
        c = getchar();
        if (c == -1) {
            break;
        }
        buf[n] = c;
        n = n + 1;
    }
    return n;
}

int main() {
    char* source = calloc(1024, sizeof(char));
    int source_len = read_all(source);

    printf("%d\n", source_len);
    printf("%s", source);

    return 0;
}
EOF
