#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9001
#define BUF_SIZE 1024

// 시간 문자열 구하는 함수 (제공된 코드 활용)
void get_current_time(char *buffer) {
    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    sprintf(buffer, "%s", asctime(timeinfo));
}

// 파일 전송 함수
void send_file(int client_sock, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("File open error");
        return; // 에러 처리 필요하지만 간단히 리턴
    }

    // 파일 크기 계산
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    // 파일 크기 전송 (long -> network byte order 고려 안함, 과제 수준 단순화)
    write(client_sock, &file_size, sizeof(file_size));

    // 클라이언트의 준비 신호 대기 (Sync)
    char ack[10];
    read(client_sock, ack, sizeof(ack));

    // 파일 내용 전송
    char buf[BUF_SIZE];
    int read_cnt;
    while ((read_cnt = fread(buf, 1, BUF_SIZE, fp)) > 0) {
        write(client_sock, buf, read_cnt);
    }
    fclose(fp);
}

int main() {
    int serv_sock, clnt_sock;
    struct sockaddr_in serv_addr, clnt_addr;
    socklen_t clnt_addr_size;
    char msg[BUF_SIZE];
    int str_len;

    serv_sock = socket(PF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(serv_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if(bind(serv_sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr))==-1) exit(1);
    if(listen(serv_sock, 5)==-1) exit(1);

    printf("MultiService Server Started on %d\n", PORT);

    while(1) {
        clnt_addr_size = sizeof(clnt_addr);
        clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_addr, &clnt_addr_size);
        if(clnt_sock == -1) continue;
        printf("Client connected\n");

        while(1) {
            // 메뉴 전송
            char *menu = "[Service List]\n1. Get Current Time\n2. Download File\n3. Echo Server\nEnter: ";
            write(clnt_sock, menu, strlen(menu) + 1);

            // 클라이언트 선택 수신 (\service X)
            memset(msg, 0, BUF_SIZE);
            str_len = read(clnt_sock, msg, BUF_SIZE);
            if(str_len <= 0) break; // 클라이언트 종료

            if(strncmp(msg, "\\service 1", 10) == 0) {
                // 1. Time
                char time_str[100];
                get_current_time(time_str);
                write(clnt_sock, time_str, strlen(time_str) + 1);
            }
            else if(strncmp(msg, "\\service 2", 10) == 0) {
                // 2. Download File
                char *file_menu = "[Available File List]\n1. Book.txt\n2. Linux.png\n3. Go back\nEnter: ";
                write(clnt_sock, file_menu, strlen(file_menu) + 1);

                // 파일 선택 수신
                memset(msg, 0, BUF_SIZE);
                read(clnt_sock, msg, BUF_SIZE);
                int file_choice = atoi(msg);

                if(file_choice == 1) send_file(clnt_sock, "Book.txt");
                else if(file_choice == 2) send_file(clnt_sock, "Linux.png");
                // 3번은 아무것도 안하고 loop 돌아서 다시 메인 메뉴로
            }
            else if(strncmp(msg, "\\service 3", 10) == 0) {
                // 3. Echo Server
                while(1) {
                    memset(msg, 0, BUF_SIZE);
                    str_len = read(clnt_sock, msg, BUF_SIZE);
                    if(str_len <= 0) break;
                    
                    if(strncmp(msg, "\\quit", 5) == 0) break; // Echo 종료 -> 메인메뉴

                    write(clnt_sock, msg, str_len); // Echo back
                }
            }
        }
        close(clnt_sock);
        printf("Client disconnected\n");
    }
    close(serv_sock);
    return 0;
}