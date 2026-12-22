#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "./sock_addr"
#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_un server_addr;
    char buf[BUF_SIZE];

    // 1. 소켓 생성
    if ((sock = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(1);
    }

    // 2. 주소 설정 및 Connect
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect error");
        exit(1);
    }

    // 3. 데이터 전송 반복
    while (1) {
        memset(buf, 0, BUF_SIZE);
        // 사용자 입력 받기
        if (fgets(buf, BUF_SIZE, stdin) == NULL) break;

        // 서버로 전송
        write(sock, buf, strlen(buf));

        // \quit 입력 시 종료
        if (strncmp(buf, "\\quit", 5) == 0) {
            break;
        }
    }

    close(sock);
    return 0;
}