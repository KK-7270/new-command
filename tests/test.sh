#!/bin/bash
# Copyright (c) 2026, Kota Kawabe
# SPDX-License-Identifier: BSD-3-Clause

set -e

# 標準入力から受け取った文字列が表示されるか確認
result=$(printf "test message\n" | ./errorcopy)

if [ "$result" = "test message" ]; then
    echo "Test passed"
else
    echo "Test failed"
    exit 1
fi
