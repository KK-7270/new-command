
# errcp

errcpは、ターミナルに出力されるエラー内容をWindowsのクリップボードにコピーし、ChatGPTなどの生成AIに簡単に貼り付けられるようにするコマンドです。

## Features

- 標準入力からテキストを読み込む。
- 受け取ったテキストをターミナルに表示する。
- テキストをWindowsのクリップボードにコピーする。
- エラー内容を生成AI向けの文章に自動整形する。
- 空入力を検出する。

## Requirements

- GCC
- Ubuntu 24.04 on WSL2
- Windows `clip.exe`

## Installation

リポジトリを取得します。

```bash
$ git clone https://github.com/KK-7270/new-command.git
$ cd new-command
```

## Build

```bash
$ gcc -Wall -Wextra -o errcp src/errcp.c
```

## Usage

通常のテキストをコピーする場合：

```bash
$ echo "Hello errcp" | ./errcp
```

コンパイラのエラーメッセージをコピーする場合：

```bash
$ gcc main.c -o main 2>&1 | ./errcp
```

入力されたエラー内容は、生成AI向けの説明文とともにクリップボードにコピーされます。

## Test

```bash
$ bash tests/test.sh
```

## License

This project is licensed under the BSD 3-Clause License.
See the LICENSE file for details.

## Copyright

Copyright (c) 2026 Kota Kawabe

