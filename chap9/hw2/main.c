#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

// 리다이렉션(<, >) 파싱 및 인자 분리
void parse_redirection_and_args(char *cmd, char **args, char **in_file, char **out_file) {
    int i = 0;
    *in_file = NULL;
    *out_file = NULL;

    char *token = strtok(cmd, " \t\n");
    while (token != NULL && i < MAX_ARGS - 1) {
        if (strcmp(token, "<") == 0) {
            token = strtok(NULL, " \t\n");
            if (token != NULL) *in_file = token;
        } else if (strcmp(token, ">") == 0) {
            token = strtok(NULL, " \t\n");
            if (token != NULL) *out_file = token;
        } else {
            args[i++] = token;
        }
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
}

// 입출력 재지정 적용 함수
void apply_redirection(char *in_file, char *out_file) {
    if (in_file != NULL) {
        int fd_in = open(in_file, O_RDONLY);
        if (fd_in < 0) {
            perror("open input file failed");
            exit(1);
        }
        dup2(fd_in, STDIN_FILENO);
        close(fd_in);
    }
    if (out_file != NULL) {
        int fd_out = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_out < 0) {
            perror("open output file failed");
            exit(1);
        }
        dup2(fd_out, STDOUT_FILENO);
        close(fd_out);
    }
}

// 파이프(|)가 포함된 명령어 처리
void execute_pipe(char *cmd1, char *cmd2) {
    int pipefd[2];
    if (pipe(pipefd) < 0) {
        perror("pipe failed");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        // 첫 번째 명령어: 표준 출력을 파이프 쓰기 끝으로 연결
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);

        char *args[MAX_ARGS], *in_f, *out_f;
        parse_redirection_and_args(cmd1, args, &in_f, &out_f);
        apply_redirection(in_f, out_f);
        execvp(args[0], args);
        perror("execvp cmd1 failed");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        // 두 번째 명령어: 표준 입력을 파이프 읽기 끝으로 연결
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        char *args[MAX_ARGS], *in_f, *out_f;
        parse_redirection_and_args(cmd2, args, &in_f, &out_f);
        apply_redirection(in_f, out_f);
        execvp(args[0], args);
        perror("execvp cmd2 failed");
        exit(1);
    }

    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
}

// 명령어 실행 분기 (파이프 vs 일반/리다이렉션/백그라운드)
void process_command(char *cmd) {
    char *pipe_pos = strchr(cmd, '|');
    if (pipe_pos != NULL) {
        *pipe_pos = '\0';
        execute_pipe(cmd, pipe_pos + 1);
        return;
    }

    int background = 0;
    char *amp = strchr(cmd, '&');
    if (amp != NULL) {
        background = 1;
        *amp = '\0';
    }

    char *args[MAX_ARGS], *in_file, *out_file;
    parse_redirection_and_args(cmd, args, &in_file, &out_file);
    if (args[0] == NULL) return;

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
    } else if (pid == 0) {
        apply_redirection(in_file, out_file);
        if (execvp(args[0], args) < 0) {
            perror("execvp failed");
            exit(1);
        }
    } else {
        if (!background) {
            waitpid(pid, NULL, 0);
        } else {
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
            break;
        }

        // 세미콜론(;) 단위 분리 실행
        char *saveptr;
        char *sub_cmd = strtok_r(line, ";", &saveptr);
        while (sub_cmd != NULL) {
            process_command(sub_cmd);
            sub_cmd = strtok_r(NULL, ";", &saveptr);
        }
    }
    return 0;
}
