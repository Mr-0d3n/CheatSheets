
```c
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>

#pragma comment(lib, "Ws2_32.lib")
#pragma comment(lib, "Iphlpapi.lib")

/* TCP状態を文字列に変換 */
const char* get_tcp_state(DWORD state)
{
    switch (state) {
    case MIB_TCP_STATE_CLOSED:      return "CLOSED";
    case MIB_TCP_STATE_LISTEN:      return "LISTENING";
    case MIB_TCP_STATE_SYN_SENT:    return "SYN_SENT";
    case MIB_TCP_STATE_SYN_RCVD:    return "SYN_RECEIVED";
    case MIB_TCP_STATE_ESTAB:       return "ESTABLISHED";
    case MIB_TCP_STATE_FIN_WAIT1:   return "FIN_WAIT_1";
    case MIB_TCP_STATE_FIN_WAIT2:   return "FIN_WAIT_2";
    case MIB_TCP_STATE_CLOSE_WAIT:  return "CLOSE_WAIT";
    case MIB_TCP_STATE_CLOSING:     return "CLOSING";
    case MIB_TCP_STATE_LAST_ACK:    return "LAST_ACK";
    case MIB_TCP_STATE_TIME_WAIT:   return "TIME_WAIT";
    case MIB_TCP_STATE_DELETE_TCB:  return "DELETE_TCB";
    default:                        return "UNKNOWN";
    }
}

/* IPv4アドレスを文字列に変換 */
void get_ipv4_address(
    DWORD address,
    char* output,
    size_t output_size,
    int resolve)
{
    struct sockaddr_in sa = { 0 };
    char hostname[NI_MAXHOST];

    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = address;

    if (resolve &&
        getnameinfo(
            (struct sockaddr*)&sa,
            sizeof(sa),
            hostname,
            sizeof(hostname),
            NULL,
            0,
            NI_NAMEREQD) == 0) {

        snprintf(output, output_size, "%s", hostname);
    }
    else {
        inet_ntop(AF_INET, &sa.sin_addr, output,
            (DWORD)output_size);
    }
}

/* IPv6アドレスを文字列に変換 */
void get_ipv6_address(
    const UCHAR* address,
    DWORD scope_id,
    char* output,
    size_t output_size,
    int resolve)
{
    struct sockaddr_in6 sa = { 0 };
    char hostname[NI_MAXHOST];

    sa.sin6_family = AF_INET6;
    memcpy(&sa.sin6_addr, address, 16);
    sa.sin6_scope_id = scope_id;

    if (resolve &&
        getnameinfo(
            (struct sockaddr*)&sa,
            sizeof(sa),
            hostname,
            sizeof(hostname),
            NULL,
            0,
            NI_NAMEREQD) == 0) {

        snprintf(output, output_size, "%s", hostname);
    }
    else {
        inet_ntop(AF_INET6, &sa.sin6_addr, output,
            (DWORD)output_size);
    }
}

/* IPv4 TCP情報 */
void show_tcp4(void)
{
    PMIB_TCPTABLE_OWNER_PID table = NULL;
    ULONG size = 0;

    GetExtendedTcpTable(
        NULL, &size, TRUE, AF_INET,
        TCP_TABLE_OWNER_PID_ALL, 0);

    table = (PMIB_TCPTABLE_OWNER_PID)malloc(size);

    if (table == NULL) {
        return;
    }

    if (GetExtendedTcpTable(
        table, &size, TRUE, AF_INET,
        TCP_TABLE_OWNER_PID_ALL, 0) != NO_ERROR) {

        free(table);
        return;
    }

    for (DWORD i = 0; i < table->dwNumEntries; i++) {

        MIB_TCPROW_OWNER_PID* row = &table->table[i];

        char local[NI_MAXHOST];
        char remote[NI_MAXHOST];

        get_ipv4_address(row->dwLocalAddr,
            local, sizeof(local), 0);

        get_ipv4_address(row->dwRemoteAddr,
            remote, sizeof(remote), 1);

        printf("%-6s %-30s %-30s %-15s %lu\n",
            "TCP",
            local,
            remote,
            get_tcp_state(row->dwState),
            row->dwOwningPid);

        printf("       Local Port: %u  Remote Port: %u\n",
            ntohs((u_short)row->dwLocalPort),
            ntohs((u_short)row->dwRemotePort));
    }

    free(table);
}

/* IPv6 TCP情報 */
void show_tcp6(void)
{
    PMIB_TCP6TABLE_OWNER_PID table = NULL;
    ULONG size = 0;

    GetExtendedTcpTable(
        NULL, &size, TRUE, AF_INET6,
        TCP_TABLE_OWNER_PID_ALL, 0);

    table = (PMIB_TCP6TABLE_OWNER_PID)malloc(size);

    if (table == NULL) {
        return;
    }

    if (GetExtendedTcpTable(
        table, &size, TRUE, AF_INET6,
        TCP_TABLE_OWNER_PID_ALL, 0) != NO_ERROR) {

        free(table);
        return;
    }

    for (DWORD i = 0; i < table->dwNumEntries; i++) {

        MIB_TCP6ROW_OWNER_PID* row = &table->table[i];

        char local[NI_MAXHOST];
        char remote[NI_MAXHOST];

        get_ipv6_address(row->ucLocalAddr,
            row->dwLocalScopeId, local, sizeof(local), 0);

        get_ipv6_address(row->ucRemoteAddr,
            row->dwRemoteScopeId, remote, sizeof(remote), 1);

        printf("%-6s [%s]:%u [%s]:%u %-15s %lu\n",
            "TCPv6",
            local,
            ntohs((u_short)row->dwLocalPort),
            remote,
            ntohs((u_short)row->dwRemotePort),
            get_tcp_state(row->dwState),
            row->dwOwningPid);
    }

    free(table);
}

/* IPv4 UDP情報 */
void show_udp4(void)
{
    PMIB_UDPTABLE_OWNER_PID table = NULL;
    ULONG size = 0;

    GetExtendedUdpTable(
        NULL, &size, TRUE, AF_INET,
        UDP_TABLE_OWNER_PID, 0);

    table = (PMIB_UDPTABLE_OWNER_PID)malloc(size);

    if (table == NULL) {
        return;
    }

    if (GetExtendedUdpTable(
        table, &size, TRUE, AF_INET,
        UDP_TABLE_OWNER_PID, 0) != NO_ERROR) {

        free(table);
        return;
    }

    for (DWORD i = 0; i < table->dwNumEntries; i++) {

        MIB_UDPROW_OWNER_PID* row = &table->table[i];

        char local[NI_MAXHOST];

        get_ipv4_address(row->dwLocalAddr,
            local, sizeof(local), 0);

        printf("%-6s %-30s:%-5u %-30s %-15s %lu\n",
            "UDP",
            local,
            ntohs((u_short)row->dwLocalPort),
            "*:*",
            "",
            row->dwOwningPid);
    }

    free(table);
}

/* IPv6 UDP情報 */
void show_udp6(void)
{
    PMIB_UDP6TABLE_OWNER_PID table = NULL;
    ULONG size = 0;

    GetExtendedUdpTable(
        NULL, &size, TRUE, AF_INET6,
        UDP_TABLE_OWNER_PID, 0);

    table = (PMIB_UDP6TABLE_OWNER_PID)malloc(size);

    if (table == NULL) {
        return;
    }

    if (GetExtendedUdpTable(
        table, &size, TRUE, AF_INET6,
        UDP_TABLE_OWNER_PID, 0) != NO_ERROR) {

        free(table);
        return;
    }

    for (DWORD i = 0; i < table->dwNumEntries; i++) {

        MIB_UDP6ROW_OWNER_PID* row = &table->table[i];

        char local[NI_MAXHOST];

        get_ipv6_address(row->ucLocalAddr,
            row->dwLocalScopeId, local, sizeof(local), 0);

        printf("%-6s [%s]:%-5u %-30s %-15s %lu\n",
            "UDPv6",
            local,
            ntohs((u_short)row->dwLocalPort),
            "*:*",
            "",
            row->dwOwningPid);
    }

    free(table);
}

int main(void)
{
    WSADATA wsaData;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("WSAStartup failed.\n");
        return 1;
    }

    printf("%-6s %-30s %-30s %-15s %s\n",
        "Proto", "Local Address",
        "Foreign Address", "State", "PID");

    printf("--------------------------------------------------------------------------\n");

    show_tcp4();
    show_tcp6();
    show_udp4();
    show_udp6();

    WSACleanup();

    return 0;
}
```
