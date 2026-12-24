
#!/bin/bash
# SPDX-FileCopyrightText: 2026 Kota Kawabe
# SPDX-License-Identifier: BSD-3-Clause

set -e

# 正常系1：GPT向けの整形と入力内容を確認
result=$(printf "test message\n" | ./errcp)

if [[ "$result" == *"以下のエラーについて、原因と解決方法を説明してください。"* ]] &&
   [[ "$result" == *"--- エラー内容 ---"* ]] &&
   [[ "$result" == *"test message"* ]] &&
   [[ "$result" == *"--- エラー内容ここまで ---"* ]]; then
    echo "Test 1 passed"
else
    echo "Test 1 failed"
    exit 1
fi

# 正常系2：複数行の入力が含まれるか
result=$(printf "line1\nline2\n" | ./errcp)

if [[ "$result" == *"line1"* && "$result" == *"line2"* ]]; then
    echo "Test 2 passed"
else
    echo "Test 2 failed"
    exit 1
fi

# 異常系：空入力を拒否するか
if printf "" | ./errcp >/dev/null 2>&1; then
    echo "Test 3 failed"
    exit 1
else
    echo "Test 3 passed"
fi

# --help の確認
if ./errcp --help >/dev/null 2>&1; then
    echo "Test 4 passed"
else
    echo "Test 4 failed"
    exit 1
fi

# 不明なオプションの確認
if ./errcp --abc >/dev/null 2>&1; then
    echo "Test 5 failed"
    exit 1
else
    echo "Test 5 passed"
fi
