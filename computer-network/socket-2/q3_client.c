#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9090
#define IP "127.0.0.1"
#define BUF_SIZE 1024
#define QUITMSG "quit"

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char buf[BUF_SIZE];

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1) exit(1);

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(IP);
    serv_addr.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect error"); exit(1);
    }

    // Reference 2 template logic: Send Only
    while (1) {
        memset(buf, 0, BUF_SIZE);
        printf("Enter: ");
        if (fgets(buf, BUF_SIZE, stdin) == NULL) break;

        // 개행문자 포함해서 전송 (서버에서 처리하거나 그대로 출력)
        // 예시 코드에는 strlen(buf)+1 로 NULL 문자까지 보내려고 함
        if (send(sock, buf, strlen(buf), 0) == -1) {
            perror("send");
            break;
        }

        // quit 입력 시 종료
        if (strncmp(buf, QUITMSG, strlen(QUITMSG)) == 0) break;
    }

    close(sock);
    return 0;
}