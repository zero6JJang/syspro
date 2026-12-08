#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

// 공백 및 탭 기준으로 명령어 인자 파싱
void parse_args(char *cmd, char **args) {
    int i = 0;
    char *token = strtok(cmd, " \t\n");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
}

// 단일 명령어 실행 (전면/후면 처리 포함)
void execute_command(char *cmd) {
    char *args[MAX_ARGS];
    int background = 0;

    // '&' 문자가 포함되어 있는지 확인 (백그라운드 실행 여부)
    char *amp = strchr(cmd, '&');
    if (amp != NULL) {
        background = 1;
        *amp = '\0'; // '&' 제거
    }

    parse_args(cmd, args);
    if (args[0] == NULL) return; // 빈 입력 무시

    // 내장 명령어 exit 처리
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
    } else if (pid == 0) {
        // 자식 프로세스: 명령어 실행
        if (execvp(args[0], args) < 0) {
            perror("execvp failed");
            exit(1);
        }
    } else {
        // 부모 프로세스
        if (!background) {
            // 전면 처리: 자식이 끝날 때까지 대기
            int status;
            waitpid(pid, &status, 0);
        } else {
            // 후면 처리: 기다리지 않고 PID 출력 후 바로 프롬프트 복귀
            printf("[Background PID: %d]\n", pid);
        }
    }
}

int main() {
    char line[MAX_CMD_LEN];

    while (1) {
        printf("[shell] ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break; // Ctrl+D (EOF) 입력 시 종료
        }

        // 세미콜론(;)으로 구분된 여러 명령어 순차 처리
        char *saveptr;
        char *sub_cmd = strtok_r(line, ";", &saveptr);
        while (sub_cmd != NULL) {
            execute_command(sub_cmd);
            sub_cmd = strtok_r(NULL, ";", &saveptr);
        }
    }
    return 0;
}
