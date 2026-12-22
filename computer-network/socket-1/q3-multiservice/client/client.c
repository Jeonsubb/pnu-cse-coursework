#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 9001
#define IP "127.0.0.1"
#define BUF_SIZE 1024

// 파일 수신 함수
void recv_file(int sock, const char *filename) {
    long file_size;
    // 파일 크기 수신
    read(sock, &file_size, sizeof(file_size));
    
    // 준비 완료 신호 전송
    write(sock, "READY", 5);

    FILE *fp = fopen(filename, "wb");
    char buf[BUF_SIZE];
    long total_read = 0;
    int read_len;

    printf("Downloading %s (%ld bytes)...\n", filename, file_size);

    while (total_read < file_size) {
        int read_request = BUF_SIZE;
        if (file_size - total_read < BUF_SIZE) read_request = file_size - total_read;
        
        read_len = read(sock, buf, read_request);
        fwrite(buf, 1, read_len, fp);
        total_read += read_len;
    }
    fclose(fp);
    printf("Download Complete!\n");
}

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char msg[BUF_SIZE];
    int str_len;

    sock = socket(PF_INET, SOCK_STREAM, 0);
    if(sock == -1) exit(1);

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(IP);
    serv_addr.sin_port = htons(PORT);

    if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr))==-1) {
        perror("connect error"); exit(1);
    }

    while(1) {
        // [Service List] 메뉴 수신 및 출력
        str_len = read(sock, msg, BUF_SIZE);
        if(str_len <= 0) break;
        printf("%s", msg);

        // 사용자 선택 입력
        char choice[10];
        fgets(choice, sizeof(choice), stdin);
        int sel = atoi(choice);

        if(sel == 1) {
            write(sock, "\\service 1", 11);
            // 시간 수신
            memset(msg, 0, BUF_SIZE);
            read(sock, msg, BUF_SIZE);
            printf("Server Time: %s", msg); // asctime은 끝에 개행 포함됨
        }
        else if(sel == 2) {
            write(sock, "\\service 2", 11);
            // 파일 목록 수신
            memset(msg, 0, BUF_SIZE);
            read(sock, msg, BUF_SIZE);
            printf("%s", msg);

            // 파일 선택
            fgets(choice, sizeof(choice), stdin);
            int f_sel = atoi(choice);
            write(sock, choice, strlen(choice)+1); // 선택지 전송

            if(f_sel == 1) recv_file(sock, "Book.txt");
            else if(f_sel == 2) recv_file(sock, "Linux.png");
            // 3번은 그냥 지나가면 됨
        }
        else if(sel == 3) {
            write(sock, "\\service 3", 11);
            printf("--- Echo Server Mode (Type \\quit to exit) ---\n");
            while(1) {
                fgets(msg, BUF_SIZE, stdin);
                // 개행문자 제거 (선택사항이나 깔끔한 출력을 위해)
                msg[strcspn(msg, "\n")] = 0;

                write(sock, msg, strlen(msg)+1);
                
                if(strncmp(msg, "\\quit", 5) == 0) break;

                // Echo 수신
                memset(msg, 0, BUF_SIZE);
                read(sock, msg, BUF_SIZE);
                printf("[You] %s\n", msg);
            }
        }
        else {
            // 예외 처리: 그냥 메뉴 다시 받도록 유도하거나 메시지 전송
            write(sock, "Wrong", 6);
        }
        printf("\n");
    }
    close(sock);
    return 0;
}