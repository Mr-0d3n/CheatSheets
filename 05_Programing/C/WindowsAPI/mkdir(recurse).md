```
c:\work\test\sample
```

```c
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <windows.h>
#include <locale.h>

 /* ディレクトリが存在するか確認 */
    int is_directory(const wchar_t* path)
{
    DWORD attr = GetFileAttributesW(path);

    if (attr == INVALID_FILE_ATTRIBUTES) {
        return 0;
    }

    return (attr & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

/* 親ディレクトリを再帰的に作成 */
int mkdir(const wchar_t* makePath)
{
    wchar_t path[MAX_PATH];
    size_t len;

    if (makePath == NULL || makePath[0] == L'\0') {
        return 1;
    }

    /* パスをコピー */
    if (wcscpy_s(path, MAX_PATH, makePath) != 0) {
        return 1;
    }

    len = wcslen(path);

    /* 末尾の区切り文字を除去 */
    while (len > 0 &&
        (path[len - 1] == L'\\' || path[len - 1] == L'/')) {

        /* C:\ のようなドライブルートは保持 */
        if (len == 3 && path[1] == L':') {
            break;
        }

        path[--len] = L'\0';
    }

    if (len == 0) {
        return 1;
    }

    /* 既にディレクトリが存在する場合 */
    if (is_directory(path)) {
        return 0;
    }

    /* ディレクトリを作成 */
    if (CreateDirectoryW(path, NULL)) {
        return 0;
    }

    /* 親ディレクトリが存在しない場合 */
    if (GetLastError() == ERROR_PATH_NOT_FOUND ||
        GetLastError() == ERROR_FILE_NOT_FOUND) {

        wchar_t* lastSeparator = wcsrchr(path, L'\\');

        wchar_t* lastForwardSlash = wcsrchr(path, L'/');

        if (lastForwardSlash != NULL &&
            (lastSeparator == NULL ||
                lastForwardSlash > lastSeparator)) {

            lastSeparator = lastForwardSlash;
        }

        /* 親ディレクトリがない相対パス */
        if (lastSeparator == NULL) {
            return 1;
        }

        /* C:\folder の場合、親は C:\ */
        if (path[1] == L':' && lastSeparator == path + 2) {
            path[3] = L'\0';
        }
        /* \folder の場合、親は \ */
        else if (lastSeparator == path) {
            path[1] = L'\0';
        }
        else {
            *lastSeparator = L'\0';
        }

        /* 親ディレクトリを再帰的に作成 */
        if (mkdir(path) != 0) {
            return 1;
        }

        /* 親の作成後、元のディレクトリを作成 */
        if (CreateDirectoryW(makePath, NULL)) {
            return 0;
        }

        /* 既に作成されている場合も成功とする */
        if (is_directory(makePath)) {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    setlocale(LC_ALL, "");

    wchar_t path[MAX_PATH];

    wprintf(L"作成するディレクトリ: ");
    fflush(stdout);

    if (fgetws(path, MAX_PATH, stdin) == NULL) {
        wprintf(L"入力エラー\n");
        fflush(stdout);
        return 1;
    }

    path[wcscspn(path, L"\r\n")] = L'\0';

    int result = mkdir(path);

    wprintf(L"mkdir result: %d\n", result);

    if (is_directory(path)) {
        wprintf(L"ディレクトリは既に存在します。\n");
    }
    else if (mkdir(path) == 0) {
        wprintf(L"ディレクトリを作成しました。\n");
    }
    else {
        wprintf(L"ディレクトリの作成に失敗しました。\n");
    }

    fflush(stdout);

    return result;
}
```