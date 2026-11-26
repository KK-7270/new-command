
/*
 * Copyright (c) 2026, Kota Kawabe
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    char buffer[1024];

    // Windowsのクリップボードへ接続
    FILE *clip = popen("clip.exe", "w");

    if (clip == NULL) {
        fprintf(stderr, "Error: clipboard unavailable\n");
        return 1;
    }

    // 標準入力から読み込む
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // 画面に表示
        printf("%s", buffer);

        // クリップボードに書き込む
        fputs(buffer, clip);
    }

    // クリップボードを閉じる
    int result = pclose(clip);

    if (result == -1) {
        fprintf(stderr, "Error: clipboard copy failed\n");
        return 1;
    }

    return 0;
}
