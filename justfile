CFLAGS := "-Wno-builtin-declaration-mismatch"

all: build

build N="1" C="43":
    #!/usr/bin/env bash
    if [[ {{N}} = 1 ]]; then
        gcc -g -O0 -o p4dcc main{{C}}.c {{CFLAGS}}
    else
        if [[ {{N}} = 2 ]]; then
            prev=""
        else
            prev=$(({{N}} - 1))
        fi
        "./p4dcc${prev}" < main{{C}}.c > main{{N}}.s
        gcc -s -Wl,-z,noexecstack -o p4dcc{{N}} main{{N}}.s
    fi

build-upto-5-gen:
    just build 1
    just build 2
    just build 3
    just build 4
    just build 5

test-self-hosted: build-upto-5-gen
    diff -u ./p4dcc2 ./p4dcc3
    diff -u ./p4dcc3 ./p4dcc4
    diff -u ./p4dcc4 ./p4dcc5

test TESTCASE="all" C="43" $BIN="p4dcc":
    #!/usr/bin/env bash
    if [[ {{TESTCASE}} = all ]]; then
        just build 1 {{C}}
        bash tests/all.sh {{C}}
    else
        just build 1 {{C}}
        bash tests/run.sh {{TESTCASE}}
    fi

test-all C="43":
    just test-self-hosted
    just test all {{C}} p4dcc
    just test all {{C}} p4dcc2
    just test all {{C}} p4dcc3
    just test all {{C}} p4dcc4
    just test all {{C}} p4dcc5

clean:
    rm -rf main*.s
    rm -rf p4dcc*
    rm -rf tests/tmp
