#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void push(struct node *top, int data);
int pop(struct node *top);
void print_stack(struct node *top);
void free_stack(struct node *top);

int main(void) {
    /* top을 더미 헤드 노드로 사용하여 top->next가 실제 스택의 맨 위를 가리키게 함 */
    struct node *top = (struct node *)malloc(sizeof(struct node));
    if (top == NULL) {
        perror("malloc");
        return 1;
    }
    top->data = 0;
    top->next = NULL;

    int input;
    printf("------------------------------------------------\n");
    printf("자연수를 입력하세요 (자연수 외 입력 시 스택 출력 후 종료):\n");

    while (1) {
        printf("> ");
        if (scanf("%d", &input) != 1) {
            /* 숫자가 아닌 문자를 입력한 경우 */
            printf("\n[자연수 외 입력 감지] 전체 스택을 출력합니다.\n");
            break;
        }
        if (input <= 0) {
            /* 0 또는 음수 등 자연수가 아닌 경우 */
            printf("\n[자연수 외 입력 감지] 전체 스택을 출력합니다.\n");
            break;
        }
        push(top, input);
        printf("pushed: %d\n", input);
    }

    printf("------------------------------------------------\n");
    print_stack(top);
    printf("------------------------------------------------\n");

    free_stack(top);
    return 0;
}

/* 스택 맨 위(top->next 앞)에 새 노드 삽입 */
void push(struct node *top, int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        perror("malloc");
        exit(1);
    }
    new_node->data = data;
    new_node->next = top->next;
    top->next = new_node;
}

/* 스택 맨 위(top->next) 노드 제거 후 값 반환 */
int pop(struct node *top) {
    if (top->next == NULL) {
        return -1;
    }
    struct node *target = top->next;
    int val = target->data;
    top->next = target->next;
    free(target);
    return val;
}

/* 현재 스택의 전체 원소 출력 (Top -> Bottom 순서) */
void print_stack(struct node *top) {
    struct node *curr = top->next;
    if (curr == NULL) {
        printf("스택이 비어 있습니다.\n");
        return;
    }
    printf("현재 스택 (TOP -> BOTTOM): ");
    while (curr != NULL) {
        printf("%d", curr->data);
        if (curr->next != NULL) {
            printf(" -> ");
        }
        curr = curr->next;
    }
    printf("\n");
}

void free_stack(struct node *top) {
    while (top->next != NULL) {
        pop(top);
    }
    free(top);
}
