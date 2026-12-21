handle.exe は、プロセスが保持しているファイル、イベント、ミューテックス、レジストリキーなどのハンドルを調査するツール。

```c
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <winternl.h>
#include <wchar.h>
#include <string.h>

#pragma comment(lib, "Advapi32.lib")

#define SYSTEM_EXTENDED_HANDLE_INFORMATION 64
#define OBJECT_NAME_INFORMATION 1
#define OBJECT_TYPE_INFORMATION 2

#define STATUS_INFO_LENGTH_MISMATCH ((LONG)0xC0000004L)

/* NT API関数ポインタの型 */
typedef LONG(NTAPI* PFN_NtQuerySystemInformation)(
    ULONG SystemInformationClass,
    PVOID SystemInformation,
    ULONG SystemInformationLength,
    PULONG ReturnLength
    );

typedef LONG(NTAPI* PFN_NtQueryObject)(
    HANDLE Handle,
    ULONG ObjectInformationClass,
    PVOID ObjectInformation,
    ULONG ObjectInformationLength,
    PULONG ReturnLength
    );

/* Unicode文字列 */
typedef struct _MY_UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
} MY_UNICODE_STRING;

/* システムハンドル情報 */
typedef struct _MY_SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX {
    PVOID Object;
    ULONG_PTR UniqueProcessId;
    ULONG_PTR HandleValue;
    ULONG GrantedAccess;
    USHORT CreatorBackTraceIndex;
    USHORT ObjectTypeIndex;
    ULONG HandleAttributes;
    ULONG Reserved;
} MY_SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX;

/* システムハンドル一覧 */
typedef struct _MY_SYSTEM_HANDLE_INFORMATION_EX {
    ULONG_PTR NumberOfHandles;
    ULONG_PTR Reserved;
    MY_SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX Handles[1];
} MY_SYSTEM_HANDLE_INFORMATION_EX;

/* オブジェクト名情報 */
typedef struct _MY_OBJECT_NAME_INFORMATION {
    MY_UNICODE_STRING Name;
} MY_OBJECT_NAME_INFORMATION;

/* オブジェクト種類情報 */
typedef struct _MY_OBJECT_TYPE_INFORMATION {
    MY_UNICODE_STRING TypeName;
} MY_OBJECT_TYPE_INFORMATION;

/* NT API関数ポインタ */
PFN_NtQuerySystemInformation pNtQuerySystemInformation = NULL;
PFN_NtQueryObject pNtQueryObject = NULL;


/* ===========================================================
* NT API初期化
* ===========================================================*/
int init_ntapi(void)
{
    HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");

    if (hNtdll == NULL) {
        return 0;
    }

    pNtQuerySystemInformation =
        (PFN_NtQuerySystemInformation)GetProcAddress(
            hNtdll,
            "NtQuerySystemInformation"
        );

    pNtQueryObject =
        (PFN_NtQueryObject)GetProcAddress(
            hNtdll,
            "NtQueryObject"
        );

    if (pNtQuerySystemInformation == NULL ||
        pNtQueryObject == NULL) {
        return 0;
    }

    return 1;
}


/* ===========================================================
* システム全体のハンドル一覧を取得
* ===========================================================*/
MY_SYSTEM_HANDLE_INFORMATION_EX* get_system_handles(void)
{
    ULONG size = 1024 * 1024;
    ULONG returnLength = 0;
    LONG status;

    MY_SYSTEM_HANDLE_INFORMATION_EX* info = NULL;

    for (int i = 0; i < 10; i++) {

        info = (MY_SYSTEM_HANDLE_INFORMATION_EX*)malloc(size);

        if (info == NULL) {
            return NULL;
        }

        status = pNtQuerySystemInformation(
            SYSTEM_EXTENDED_HANDLE_INFORMATION,
            info,
            size,
            &returnLength
        );

        if (status >= 0) {
            return info;
        }

        free(info);
        info = NULL;

        if (status != STATUS_INFO_LENGTH_MISMATCH) {
            return NULL;
        }

        if (returnLength > size) {
            size = returnLength + 1024 * 1024;
        }
        else {
            size *= 2;
        }
    }

    return NULL;
}


/* ===========================================================
* オブジェクト情報を取得
* ===========================================================*/
void get_object_info(
    HANDLE hObject,
    wchar_t* typeName,
    size_t typeSize,
    wchar_t* objectName,
    size_t nameSize)
{
    ULONG size = 4096;
    ULONG returnLength = 0;

    PVOID buffer = NULL;
    LONG status;

    typeName[0] = L'\0';
    objectName[0] = L'\0';

    /* オブジェクト種類を取得 */
    for (int i = 0; i < 5; i++) {

        buffer = malloc(size);

        if (buffer == NULL) {
            return;
        }

        status = pNtQueryObject(
            hObject,
            OBJECT_TYPE_INFORMATION,
            buffer,
            size,
            &returnLength
        );

        if (status >= 0) {

            MY_OBJECT_TYPE_INFORMATION* info =
                (MY_OBJECT_TYPE_INFORMATION*)buffer;

            if (info->TypeName.Buffer != NULL) {

                wcsncpy_s(
                    typeName,
                    typeSize,
                    info->TypeName.Buffer,
                    info->TypeName.Length / sizeof(WCHAR)
                );
            }

            free(buffer);
            buffer = NULL;
            break;
        }

        free(buffer);
        buffer = NULL;

        if (status != STATUS_INFO_LENGTH_MISMATCH) {
            break;
        }

        size = returnLength > size
            ? returnLength + 1024
            : size * 2;
    }

    /* オブジェクト名を取得 */
    size = 4096;

    for (int i = 0; i < 5; i++) {

        buffer = malloc(size);

        if (buffer == NULL) {
            return;
        }

        status = pNtQueryObject(
            hObject,
            OBJECT_NAME_INFORMATION,
            buffer,
            size,
            &returnLength
        );

        if (status >= 0) {

            MY_OBJECT_NAME_INFORMATION* info =
                (MY_OBJECT_NAME_INFORMATION*)buffer;

            if (info->Name.Buffer != NULL &&
                info->Name.Length > 0) {

                wcsncpy_s(
                    objectName,
                    nameSize,
                    info->Name.Buffer,
                    info->Name.Length / sizeof(WCHAR)
                );
            }

            free(buffer);
            buffer = NULL;
            break;
        }

        free(buffer);
        buffer = NULL;

        if (status != STATUS_INFO_LENGTH_MISMATCH) {
            break;
        }

        size = returnLength > size
            ? returnLength + 1024
            : size * 2;
    }
}


/* ===========================================================
* プロセス名を取得
* ===========================================================*/
void get_process_name(
    HANDLE hProcess,
    wchar_t* name,
    DWORD size)
{
    DWORD length = size;

    if (!QueryFullProcessImageNameW(
        hProcess,
        0,
        name,
        &length)) {

        wcscpy_s(name, size, L"Unknown");
        return;
    }

    /* フルパスからファイル名を取り出す */
    wchar_t* p = wcsrchr(name, L'\\');

    if (p != NULL) {

        memmove(
            name,
            p + 1,
            (wcslen(p + 1) + 1) * sizeof(WCHAR)
        );
    }
}


/* ===========================================================
* メイン処理
* ===========================================================*/
int main(void)
{
    if (!init_ntapi()) {
        wprintf(L"NT API initialization failed.\n");
        return 1;
    }

    MY_SYSTEM_HANDLE_INFORMATION_EX* handles =
        get_system_handles();

    if (handles == NULL) {
        wprintf(L"Failed to get system handles.\n");
        return 1;
    }

    wprintf(
        L"%-10s %-25s %-12s %-20s %s\n",
        L"PID",
        L"Process",
        L"Handle",
        L"Type",
        L"Name"
    );

    wprintf(
        L"--------------------------------------------------------------------------\n"
    );

    ULONG_PTR count = handles->NumberOfHandles;

    for (ULONG_PTR i = 0; i < count; i++) {

        MY_SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX* entry =
            &handles->Handles[i];

        DWORD pid = (DWORD)entry->UniqueProcessId;

        /* 対象プロセスを開く */
        HANDLE hProcess = OpenProcess(
            PROCESS_DUP_HANDLE |
            PROCESS_QUERY_LIMITED_INFORMATION,
            FALSE,
            pid
        );

        if (hProcess == NULL) {
            continue;
        }

        HANDLE hDuplicate = NULL;

        /* 対象プロセスのハンドルを複製 */
        BOOL duplicated = DuplicateHandle(
            hProcess,
            (HANDLE)entry->HandleValue,
            GetCurrentProcess(),
            &hDuplicate,
            0,
            FALSE,
            DUPLICATE_SAME_ACCESS
        );

        if (!duplicated) {
            CloseHandle(hProcess);
            continue;
        }

        wchar_t processName[MAX_PATH] = L"Unknown";
        wchar_t typeName[128] = L"";
        wchar_t objectName[1024] = L"";

        /* プロセス名 */
        get_process_name(
            hProcess,
            processName,
            MAX_PATH
        );

        /* オブジェクト情報 */
        get_object_info(
            hDuplicate,
            typeName,
            128,
            objectName,
            1024
        );

        /* 結果表示 */
        wprintf(
            L"%-10lu %-25ls 0x%-10llX %-20ls %ls\n",
            pid,
            processName,
            (unsigned long long)entry->HandleValue,
            typeName[0] ? typeName : L"Unknown",
            objectName[0] ? objectName : L"-"
        );

        /* ハンドル解放 */
        CloseHandle(hDuplicate);
        CloseHandle(hProcess);
    }

    free(handles);

    return 0;
}
```