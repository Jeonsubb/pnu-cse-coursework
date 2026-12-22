#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9000
#define IP "127.0.0.1" // 로컬호스트
#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if(sock == -1) { perror("socket error"); exit(1); }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(IP);
    serv_addr.sin_port = htons(PORT);

    if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect error"); exit(1);
    }

    while(1) {
        // 1. 송신 (먼저 보냄)
        memset(send_buf, 0, BUF_SIZE);
        if(fgets(send_buf, BUF_SIZE, stdin) == NULL) break;

        write(sock, send_buf, strlen(send_buf));
        if(strncmp(send_buf, "\\quit", 5) == 0) break;

        // 2. 수신
        memset(recv_buf, 0, BUF_SIZE);
        int len = read(sock, recv_buf, BUF_SIZE);
        if(len <= 0) break;

        if(strncmp(recv_buf, "\\quit", 5) == 0) {
            printf("Server sent quit. Bye!\n");
            break;
        }
        printf("[You] %s", recv_buf);
    }

    close(sock);
    return 0;
}