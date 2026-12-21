```cmd
tasklist /m
```

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include <tlhelp32.h>
#include <wchar.h>

int main()
{
    // ロケールを日本に設定
    setlocale(LC_ALL, "Japanese");

    // コンソール出力をUTF-8に設定
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // プロセス情報のスナップショットを取得
    HANDLE hProcessSnap = CreateToolhelp32Snapshot(
        TH32CS_SNAPPROCESS,
        0
    );

    if (hProcessSnap == INVALID_HANDLE_VALUE)
    {
        wprintf(L"CreateToolhelp32Snapshot failed: %lu\n",
            GetLastError());
        return 1;
    }

    PROCESSENTRY32 pe = { 0 };
    pe.dwSize = sizeof(PROCESSENTRY32);

    // 最初のプロセスを取得
    if (!Process32First(hProcessSnap, &pe))
    {
        wprintf(L"Process32First failed: %lu\n", GetLastError());
        CloseHandle(hProcessSnap);
        return 1;
    }

    wprintf(L"============================================================\n");
    wprintf(L"%-30ls %-10ls %ls\n",
        L"Process Name",
        L"PID",
        L"Modules");
    wprintf(L"============================================================\n");

    // プロセスを順番に列挙
    do
    {
        wprintf(L"\n%-30ls %-10lu\n",
            pe.szExeFile,
            pe.th32ProcessID
        );

        // 対象プロセスのモジュール情報を取得
        HANDLE hModuleSnap = CreateToolhelp32Snapshot(
            TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32,
            pe.th32ProcessID
        );

        if (hModuleSnap == INVALID_HANDLE_VALUE)
        {
            wprintf(L"  [Module enumeration failed: %lu]\n",
                GetLastError());
            continue;
        }

        MODULEENTRY32 me = { 0 };
        me.dwSize = sizeof(MODULEENTRY32);

        // 最初のモジュールを取得
        if (Module32First(hModuleSnap, &me))
        {
            do
            {
                wprintf(L"  %ls\n", me.szModule);

            } while (Module32Next(hModuleSnap, &me));
        }
        else
        {
            wprintf(L"  [Module32First failed: %lu]\n",
                GetLastError());
        }

        // モジュールスナップショットを解放
        CloseHandle(hModuleSnap);

    } while (Process32Next(hProcessSnap, &pe));

    // プロセススナップショットを解放
    CloseHandle(hProcessSnap);

    return 0;
}
```