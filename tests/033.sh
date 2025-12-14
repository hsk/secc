set -e

cat <<'EOF' > expected
42,123
EOF
bash ../../test_diff.sh <<'EOF'
int printf();

int main() {
    int _a = 41;
    int _b = 122;

    printf("%d,%d\n", ++_a, ++_b);

    return 0;
}
EOF
