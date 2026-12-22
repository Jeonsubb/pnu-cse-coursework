#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// 시그널 핸들러 함수
void handler(int sig) {
    printf("Handler is called.\n");
    exit(EXIT_SUCCESS);
}

int main() {
    // SIGINT 시그널(Ctrl+C)이 발생하면 handler 함수가 호출되도록 등록
    if (signal(SIGINT, handler) == SIG_ERR) {
        perror("signal error");
        exit(EXIT_FAILURE);
    }

    printf("Sleep begins!\n");

    // 1000초 동안 대기 (이 도중에 Ctrl+C를 입력해야 함)
    sleep(1000);

    printf("Wake up!\n");

    return 0;
}