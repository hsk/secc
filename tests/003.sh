bash ../../test_exit_code.sh 32 <<'EOF'
int main() {
    return 2*3+4*5+10/2+3%2;
}
EOF
