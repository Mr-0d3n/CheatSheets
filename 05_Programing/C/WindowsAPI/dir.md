mode 1 dir 
mode 2 dir /b

```

```

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <windows.h>
#include <string.h>

int main()
{
	// ロケールを日本に設定
	setlocale(LC_ALL, "Japanese");

	int mode;
	char path[MAX_PATH];

	printf("================================\n");
	printf("     Windows Directory Tool\n");
	printf("================================\n\n");

	printf("[1] 詳細表示（dir）\n");
	printf("[2] 簡易表示（dir /b）\n\n");
	printf("表示形式を選択してください: ");

	if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
	{
		printf("無効な選択です。\n");
		return 1;
	}

	// カレントディレクトリを取得
	if (GetCurrentDirectoryA(MAX_PATH, path) == 0)
	{
		printf("GetCurrentDirectoryA failed: %lu\n", GetLastError());
		return 1;
	}

	// 検索パターンを作成
	size_t len = strlen(path);

	if (len + 3 > sizeof(path))
	{
		printf("パスが長すぎます。\n");
		return 1;
	}

	strcat(path, "\\*");

	WIN32_FIND_DATAA findData;

	// ファイル検索開始
	HANDLE hFind = FindFirstFileA(path, &findData);

	if (hFind == INVALID_HANDLE_VALUE)
	{
		printf("FindFirstFileA failed: %lu\n", GetLastError());
		return 1;
	}

	printf("\n");

	// ファイルを列挙
	do
	{
		// . と .. を除外
		if (strcmp(findData.cFileName, ".") == 0 ||
			strcmp(findData.cFileName, "..") == 0)
		{
			continue;
		}

		if (mode == 2)
		{
			// 簡易表示
			printf("%s\n", findData.cFileName);
		}
		else
		{
			// FILETIMEをSYSTEMTIMEに変換
			SYSTEMTIME st;

			FileTimeToSystemTime(&findData.ftLastWriteTime, &st);

			// ファイルサイズ取得
			ULONGLONG fileSize =
				((ULONGLONG)findData.nFileSizeHigh << 32) |
				findData.nFileSizeLow;

			// 詳細表示
			printf("%04d/%02d/%02d %02d:%02d",
				st.wYear,
				st.wMonth,
				st.wDay,
				st.wHour,
				st.wMinute);

			printf(" %12llu %s\n",
				fileSize,
				findData.cFileName);
		}

	} while (FindNextFileA(hFind, &findData));

	// 検索ハンドルを解放
	FindClose(hFind);

	return 0;
}
```