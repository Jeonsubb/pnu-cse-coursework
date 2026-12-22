#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9000 // 포트번호 (필요시 변경)
#define BUF_SIZE 1024

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_sz;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    server_sock = socket(PF_INET, SOCK_STREAM, 0);
    if(server_sock == -1) { perror("socket error"); exit(1); }

    int opt = 1; // TIME_WAIT 상태의 포트 재사용
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if(bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind error"); exit(1);
    }

    if(listen(server_sock, 5) == -1) { perror("listen error"); exit(1); }
    
    printf("Waiting for client on port %d...\n", PORT);

    client_addr_sz = sizeof(client_addr);
    client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &client_addr_sz);
    if(client_sock == -1) { perror("accept error"); exit(1); }
    printf("Connected!\n");

    while(1) {
        // 1. 수신 (Client가 먼저 보냄)
        memset(recv_buf, 0, BUF_SIZE);
        int len = read(client_sock, recv_buf, BUF_SIZE);
        if(len <= 0) break;

        if(strncmp(recv_buf, "\\quit", 5) == 0) {
            printf("Client sent quit. Bye!\n");
            break;
        }
        printf("[You] %s", recv_buf);

        // 2. 송신
        memset(send_buf, 0, BUF_SIZE);
        if(fgets(send_buf, BUF_SIZE, stdin) == NULL) break;
        
        write(client_sock, send_buf, strlen(send_buf));
        if(strncmp(send_buf, "\\quit", 5) == 0) break;
    }

    close(client_sock);
    close(server_sock);
    return 0;
}