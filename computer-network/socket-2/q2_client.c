#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9000
#define IP "127.0.0.1"
#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char message[BUF_SIZE];
    int str_len;

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1) exit(1);

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(IP);
    serv_addr.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect error"); exit(1);
    }

    while (1) {
        // 메시지 입력
        printf("Enter message: ");
        fgets(message, BUF_SIZE, stdin);

        // quit 입력 시 종료
        if (strncmp(message, "quit", 4) == 0) {
            write(sock, message, strlen(message));
            break;
        }

        // 서버로 전송
        write(sock, message, strlen(message));

        // 서버로부터 Echo 수신
        str_len = read(sock, message, BUF_SIZE - 1);
        if (str_len <= 0) break;
        message[str_len] = 0;
        
        printf("%s", message); // 서버가 이미 개행을 포함해서 보냄
    }
    close(sock);
    return 0;
}