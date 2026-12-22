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
    int server_sock, client_sock;
    struct sockaddr_un server_addr, client_addr;
    socklen_t client_addr_len;
    char buf[BUF_SIZE];

    // 기존 소켓 파일이 있다면 삭제 (bind 에러 방지)
    unlink(SOCKET_PATH);

    // 1. 소켓 생성
    if ((server_sock = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(1);
    }

    // 2. 주소 설정 및 Bind
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strncpy(server_addr.sun_path, SOCKET_PATH, sizeof(server_addr.sun_path) - 1);

    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind error");
        exit(1);
    }

    // 3. Listen
    if (listen(server_sock, 5) == -1) {
        perror("listen error");
        exit(1);
    }

    printf("Server waiting for connection...\n");

    // 4. Accept
    client_addr_len = sizeof(client_addr);
    client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_sock == -1) {
        perror("accept error");
        exit(1);
    }
    printf("Client connected.\n");

    // 5. 데이터 수신 반복
    while (1) {
        memset(buf, 0, BUF_SIZE);
        int len = read(client_sock, buf, BUF_SIZE);
        if (len <= 0) break;

        // \quit 확인 (개행문자 처리를 위해 strncmp 사용)
        if (strncmp(buf, "\\quit", 5) == 0) {
            printf("Quit message received. Terminating...\n");
            break;
        }

        printf("Received: %s", buf);
    }

    close(client_sock);
    close(server_sock);
    unlink(SOCKET_PATH); // 종료 시 소켓 파일 삭제
    return 0;
}