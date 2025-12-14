set -e

cat <<'EOF' > expected
EOF
bash ../../test_diff.sh <<'EOF'
int main() {
    int a1;
    int* a2;
    char a3;
    char* a4;
    long a5;
    long* a6;
    void* a8;
    int** a10;
    char** a12;
    long** a14;
    void** a16;
    int*** a18;
    char*** a20;
    long*** a22;
    void*** a24;
    return 0;
}
EOF

cat <<'EOF' > expected
123
EOF
bash ../../test_diff.sh <<'EOF'
int printf();

void foo_bar(int hoge_piyo) {
    printf("%d\n", hoge_piyo);
}

int main() {
    foo_bar(123);
    return 0;
}
EOF
