#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

typedef void (*sighandler_t)(int);

/* sigaction()을 이용해 직접 구현한 signal() 함수 */
sighandler_t my_signal(int signo, sighandler_t func) {
    struct sigaction act, oldact;

    act.sa_handler = func;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    if (sigaction(signo, &act, &oldact) < 0) {
        return SIG_ERR;
    }
    return oldact.sa_handler;
}

void alarmHandler(int signo) {
    printf("Wake up\n");
    exit(0);
}

int main(void) {
    my_signal(SIGALRM, alarmHandler);
    alarm(5);

    int sec = 0;
    while (1) {
        sleep(1);
        sec++;
        printf("%d second\n", sec);
    }

    return 0;
}
