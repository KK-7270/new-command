# errorcopy

このコマンドはターミナルに生成されるエラーをクリップボードにコピーし、chatGPT等に楽に貼り付けられるようにする。

## Features

- 標準入力からテキストを読み込む。
- 受け取ったテキストを表示。
- テキストをクリップボードにコピー。

## Requirements

- GCC
- Ubuntu on WSL
- Windows `clip.exe`

## Build

```bash
gcc -Wall -Wextra -o errorcopy src/errorcopy.c
```

## Usage

```bash
echo "Hello errorcopy" | ./errorcopy
```

コンパイラのエラーメッセージもコピー可。

```bash
gcc main.c -o main 2>&1 | ./errorcopy
```

## License

This project is licensed under the BSD 3-Clause License.
See the LICENSE file for details.
