# secc

secc is a small, but self-hosted C compiler. It takes C source code and compiles it to assembly language. For assembling and linking, it deletegates to gcc as-is.

This project was started to prove the hypothesis: "Could a self-hostable C compiler be built in four days, if the feature set is carefully limited?" - "P4D" stands for the ISO 8601 notation meaning "four days." However, I actually completed the project by the morning of the third day.

The code is written following the instructions at https://www.sigbus.info/compilerbook, and several key design decisions were inspired by the book.


## Dependencies

* gcc
* [just](https://github.com/casey/just), a general-purpose task runner


## Build

```
$ just build
```


## Test

```
$ just test
$ just test-all  # test all things, including binary equiality between generations
```


## Design

To meet the four-day goal, many design decisions were made to reduce complexity (ideas directly taken from https://www.sigbus.info/compilerbook are not listed):

* Simplified declaration syntax
    * No support for `typedef`
        * Structs always begin with `struct` keyword
    * No support for array types
        * No stack-allocated arrays
        * All arrays are heap-allocated and accessed via pointers
    * No support for function types
    * Type information always precede the variable name
* Minimal syntax sugar
    * ~~No increment/decrement operators~~
        * Partially implemented after self-hosting
    * ~~No compound assignment operators~~
        * Implemented after self-hosting
    * ~~No `while`~~
        * Implemented after self-hosting
    * No `switch`
* Limited preprocessor
    * Supports only simple `#define` that replaces identifiers with single integer or identifier
* No global variables
    * Including `stdin`, `stdout`, and `stderr`
    * Only function/struct definitions/declarations are allowed at the top level
* No variable shadowing
    * All variables are function-scoped


## License

See [LICENSE](./LICENSE).

## 各段階の説明

- 001 整数値
- 002 加算と引算
- 003 掛け算,割り算,あまり
- 004 かっこ
- 005 単項マイナス
- 006 比較
- 007 ローカル変数
- 008 変数を使った式
- 009 if
- 010 for
- 011 continue,break
- 012 複数関数
- 013 関数の引数, fib (再帰関数)
- 014 文字列,printf,FizzBuzz
- 015 ポインタ
- 016 アドレス演算子: &, 間接参照演算子: *, ポインタ演算
- 017 sizeof
- 018 #define
- 019 構造体の定義・宣言
- 020 構造体の sizeof
- 021 メンバーアクセス
- 022 論理演算子 &&、||
- 023 初期化式つきの変数定義
- 024 文字リテラル
- 025 配列アクセス
- 026 構造体を返す関数定義 todo 消したい
- 027 !演算子
- 028 ->演算子
- 029 返り値なしの return
- 030 getchar,暗黙のchar->intのキャスト
- 031 forの省略 while
- 032 += -= 演算子
- 033 _から始まる識別子 ++ --
