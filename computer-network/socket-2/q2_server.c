#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT 9000
#define BUF_SIZE 1024

// 자식 프로세스 종료 시 좀비 프로세스 방지
void read_childproc(int sig) {
    int status;
    pid_t id = waitpid(-1, &status, WNOHANG);
}

int main() {
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_addr, clnt_addr;
    socklen_t clnt_addr_size;
    char buf[BUF_SIZE];
    pid_t pid;
    int client_cnt = 0; // 접속자 수 카운트

    // 좀비 프로세스 처리를 위한 시그널 등록
    struct sigaction act;
    act.sa_handler = read_childproc;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    sigaction(SIGCHLD, &act, 0);

    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(serv_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(serv_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind error"); exit(1);
    }
    if (listen(serv_sock, 5) == -1) {
        perror("listen error"); exit(1);
    }

    printf("Concurrent Echo Server Started on %d\n", PORT);

    while (1) {
        clnt_addr_size = sizeof(clnt_addr);
        clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_addr, &clnt_addr_size);
        
        if (clnt_sock == -1) continue;

        // 새로운 클라이언트 접속 시 카운트 증가 및 출력
        client_cnt++;
        printf("New Client!\n");
        printf("Number of service client : %d\n", client_cnt);

        pid = fork(); // 자식 프로세스 생성

        if (pid == -1) {
            close(clnt_sock);
            continue;
        }

        if (pid == 0) { // 자식 프로세스 (클라이언트 처리 담당)
            close(serv_sock); // 자식은 리스닝 소켓 필요 없음
            
            while (1) {
                int str_len = read(clnt_sock, buf, BUF_SIZE);
                if (str_len <= 0) break;
                
                buf[str_len] = 0;
                
                // quit 메시지 수신 시 종료
                if (strncmp(buf, "quit", 4) == 0) break;

                // 화면 출력 (문제 요구사항: Recv from Client...)
                // 개행 문자 처리
                buf[strcspn(buf, "\n")] = 0; 
                printf("Recv from Client: %s\n", buf);

                // Echo 메시지 전송
                char send_msg[BUF_SIZE + 20];
                sprintf(send_msg, "Recv from Server: %s\n", buf);
                write(clnt_sock, send_msg, strlen(send_msg));
            }
            
            close(clnt_sock);
            // printf("Client disconnected...\n"); 
            return 0; // 자식 프로세스 종료
        }
        else { // 부모 프로세스
            close(clnt_sock); // 부모는 클라이언트 소켓 필요 없음
        }
    }
    close(serv_sock);
    return 0;
}