#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 9090
#define BUF_SIZE 1024
#define N_CLIENT 3 // 최대 3명 접속

int main() {
    int access_sock;
    int comm_sock[N_CLIENT];
    struct sockaddr_in serv_addr, clnt_addr;
    socklen_t clnt_addr_sz;
    fd_set readfds;
    int max_fd, ret, i;
    char buf[BUF_SIZE];

    // 소켓 초기화 (0으로)
    for(i=0; i<N_CLIENT; i++) comm_sock[i] = 0;

    access_sock = socket(PF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(access_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(access_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) exit(1);
    if (listen(access_sock, 5) == -1) exit(1);

    clnt_addr_sz = sizeof(clnt_addr);

    // 1. 3명의 클라이언트 접속 대기 (Blocking Accept)
    // 문제의 예시 코드 흐름상, 채팅 시작 전에 3명이 다 들어와야 함
    for (i = 0; i < N_CLIENT; i++) {
        comm_sock[i] = accept(access_sock, (struct sockaddr*)&clnt_addr, &clnt_addr_sz);
        if (comm_sock[i] == -1) {
            perror("accept error");
        } else {
            printf("Client #%d connected.\n", i + 1);
        }
    }

    // 2. Select를 이용한 다중 채팅 처리
    while (1) {
        printf("waiting at select...\n");

        FD_ZERO(&readfds);
        max_fd = 0;

        // 연결된 소켓들을 관찰 대상에 등록
        for (i = 0; i < N_CLIENT; i++) {
            if (comm_sock[i] > 0) {
                FD_SET(comm_sock[i], &readfds);
                if (comm_sock[i] > max_fd) max_fd = comm_sock[i];
            }
        }

        // 타임아웃 없이 blocking 모드로 select 호출
        ret = select(max_fd + 1, &readfds, NULL, NULL, NULL);

        printf("select returned: %d\n", ret);

        if (ret == -1) {
            perror("select error");
            break;
        }

        // 어느 클라이언트가 보냈는지 확인
        for (i = 0; i < N_CLIENT; i++) {
            if (FD_ISSET(comm_sock[i], &readfds)) {
                memset(buf, 0, BUF_SIZE);
                int str_len = recv(comm_sock[i], buf, BUF_SIZE, 0);
                
                if (str_len <= 0) {
                    // 연결 종료 처리 (문제 예시에는 없으나 안전을 위해)
                    close(comm_sock[i]);
                    comm_sock[i] = 0;
                } else {
                    // 개행 문자 제거
                    buf[strcspn(buf, "\n")] = 0;
                    printf("MSG from Client %d: %s\n", i, buf);
                }
            }
        }
    }

    close(access_sock);
    return 0;
}