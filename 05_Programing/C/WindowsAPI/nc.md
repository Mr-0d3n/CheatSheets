```c
#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <winsock2.h>
#include <Windows.h>

#pragma comment(lib, "Ws2_32.lib")

int server();
int client();

int main(int argc, char** argv)
{
    int mode = 0;
    int res = 0;

    // ロケールを日本に設定
    setlocale(LC_ALL, "Japanese");

    // Winsock初期化
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }

    // 動作構成を選択
    printf("select mode (server:1, client:2):");
    scanf("%d", &mode);

    if (mode == 1)
    {
        // サーバとして起動
        res = server();
    }
    else if (mode == 2)
    {
        // クライアントとして起動
        res = client();
    }
    else
    {
        printf("Invalid mode.\n");
        res = 1;
    }

    // Winsock終了
    WSACleanup();

    if (res == 1)
    {
        return 1;
    }

    return 0;
}

/* クライアント機能関数
 * nc ipaddr port
 */
int client()
{
    // 接続先の入力
    char ip[16] = { 0 };
    int port;

    printf("ip address: ");
    scanf("%15s", ip);

    printf("port: ");
    scanf("%d", &port);

    // ソケット作成
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (sock == INVALID_SOCKET)
    {
        printf("socket failed: %d\n", WSAGetLastError());
        return 1;
    }

    // 接続先情報設定
    struct sockaddr_in serverAddr = { 0 };

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons((u_short)port);
    serverAddr.sin_addr.s_addr = inet_addr(ip);

    // サーバへ接続
    if (connect(sock, (struct sockaddr*)&serverAddr,
        sizeof(serverAddr)) == SOCKET_ERROR)
    {
        printf("connect failed: %d\n", WSAGetLastError());
        closesocket(sock);
        return 1;
    }

    printf("\nConnected to server!\n");

    char sendBuf[1024];
    char recvBuf[1024];

    // 通信ループ
    while (1)
    {
        printf("\nSend> ");

        if (scanf(" %1023[^\n]", sendBuf) != 1)
        {
            break;
        }

        // データ送信
        if (send(sock, sendBuf, (int)strlen(sendBuf), 0) == SOCKET_ERROR)
        {
            printf("send failed: %d\n", WSAGetLastError());
            break;
        }

        if (strcmp(sendBuf, "exit") == 0)
        {
            break;
        }

        // データ受信
        int recvLen = recv(sock, recvBuf, sizeof(recvBuf) - 1, 0);

        if (recvLen <= 0)
        {
            printf("Connection closed.\n");
            break;
        }

        recvBuf[recvLen] = '\0';

        printf("Receive> %s\n", recvBuf);
    }

    // ソケット解放
    closesocket(sock);

    return 0;
}

/* サーバ機能関数
 * nc -l -p portnum
 */
int server()
{
    // 待ち受けポート入力
    int port;

    printf("port:");
    scanf("%d", &port);

    // 待ち受けソケット作成
    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (listenSock == INVALID_SOCKET)
    {
        printf("socket failed: %d\n", WSAGetLastError());
        return 1;
    }

    // サーバ情報設定
    struct sockaddr_in serverAddr = { 0 };

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons((u_short)port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // バインド
    if (bind(listenSock, (struct sockaddr*)&serverAddr,
        sizeof(serverAddr)) == SOCKET_ERROR)
    {
        printf("bind failed: %d\n", WSAGetLastError());
        closesocket(listenSock);
        return 1;
    }

    // 接続待ち受け開始
    if (listen(listenSock, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("listen failed: %d\n", WSAGetLastError());
        closesocket(listenSock);
        return 1;
    }

    printf("\nWaiting for connection...\n");

    // クライアント接続受付
    SOCKET clientSock = accept(listenSock, NULL, NULL);

    if (clientSock == INVALID_SOCKET)
    {
        printf("accept failed: %d\n", WSAGetLastError());
        closesocket(listenSock);
        return 1;
    }

    printf("Client connected!\n");

    char sendBuf[1024];
    char recvBuf[1024];

    // 通信ループ
    while (1)
    {
        // データ受信
        int recvLen = recv(clientSock, recvBuf, sizeof(recvBuf) - 1, 0);

        if (recvLen <= 0)
        {
            printf("Connection closed.\n");
            break;
        }

        recvBuf[recvLen] = '\0';

        printf("\nReceive> %s\n", recvBuf);

        if (strcmp(recvBuf, "exit") == 0)
        {
            break;
        }

        // データ送信
        printf("Send> ");

        if (scanf(" %1023[^\n]", sendBuf) != 1)
        {
            break;
        }

        if (send(clientSock, sendBuf, (int)strlen(sendBuf), 0) == SOCKET_ERROR)
        {
            printf("send failed: %d\n", WSAGetLastError());
            break;
        }

        if (strcmp(sendBuf, "exit") == 0)
        {
            break;
        }
    }

    // ソケット解放
    closesocket(clientSock);
    closesocket(listenSock);

    return 0;
}
```