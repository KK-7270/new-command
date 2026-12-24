
#!/bin/bash
# SPDX-FileCopyrightText: 2026 Kota Kawabe
# SPDX-License-Identifier: BSD-3-Clause

set -e

# 正常系1：入力した文字列が含まれるか
result=$(printf "test message\n" | ./errcp)

if [[ "$result" == *"test message"* ]]; then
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

