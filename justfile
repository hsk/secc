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

build-upto-5-gen C="43":
    just build 1 {{C}}
    just build 2 {{C}}
    just build 3 {{C}}
    just build 4 {{C}}
    just build 5 {{C}}

test-self-hosted C="43":
    just build-upto-5-gen {{C}}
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

tests:
    just test all 01
    just test all 03
    just test all 04
    just test all 05
    just test all 06
    just test all 08
    just test all 09
    just test all 10
    just test all 11
    just test all 13
    just test all 14
    just test all 15
    just test all 16
    just test all 17
    just test all 19
    just test all 20
    just test all 21
    just test all 22
    just test all 23
    just test all 24
    just test all 25
    just test all 26
    just test all 27
    just test all 28
    just test all 29
    just test all 30
    just test all 31
    just test all 32
    just test all 33
    just test all 34
    just test all 35
    just test all 36
    just test all 37
    just test all 38
    just test all 39
    just test all 40
    just test all 41
    just test all 42
    just test all 43

test-all C="43":
    just test-self-hosted {{C}}
    just test all {{C}} p4dcc
    just test all {{C}} p4dcc2
    just test all {{C}} p4dcc3
    just test all {{C}} p4dcc4
    just test all {{C}} p4dcc5

clean:
    rm -rf main*.s
    rm -rf p4dcc*
    rm -rf tests/tmp
