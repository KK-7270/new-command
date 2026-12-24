
/*
 * SPDX-FileCopyrightText: 2026 Kota Kawabe
 * SPDX-License-Identifier: BSD-3-Clause
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    char buffer[1024];

    // ヘルプ表示
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        printf("errcp - Copy error messages to clipboard\n\n");
        printf("Usage:\n");
        printf("  command | ./errcp\n");
        printf("  ./errcp --help\n\n");
        printf("Description:\n");
        printf("  Reads text from standard input, displays it,\n");
        printf("  and copies it to the Windows clipboard.\n");
        printf("  The text is formatted for generative AI.\n");
        return 0;
    }

    // 不明なオプションを拒否
    if (argc > 1) {
        fprintf(stderr, "Error: unknown option\n");
        fprintf(stderr, "Use --help for usage information.\n");
        return 1;
    }

    // 最初の入力を確認
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Error: no input provided\n");
        return 1;
    }

    // Windowsのクリップボードへ接続
    FILE *clip = popen("clip.exe", "w");

    if (clip == NULL) {
        fprintf(stderr, "Error: clipboard unavailable\n");
        return 1;
    }

    // GPT向けの説明文
    const char *prompt =
        "以下のエラーについて、原因と解決方法を説明してください。\n\n"
        "--- エラー内容 ---\n";

    printf("%s", prompt);
    fputs(prompt, clip);

    // 標準入力から読み込む
    do {
        printf("%s", buffer);
        fputs(buffer, clip);
    } while (fgets(buffer, sizeof(buffer), stdin) != NULL);

    // エラー内容の終了部分
    const char *end =
        "\n--- エラー内容ここまで ---\n";

    printf("%s", end);
    fputs(end, clip);

    // クリップボードを閉じる
    int result = pclose(clip);

    if (result == -1) {
        fprintf(stderr, "Error: clipboard copy failed\n");
        return 1;
    }

    return 0;
}

