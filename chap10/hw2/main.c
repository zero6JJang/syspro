#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void addq(struct node **front, struct node **rear, int data);
int delete(struct node **front, struct node **rear);
void print_queue(struct node *front);
void free_queue(struct node **front, struct node **rear);

int main(void) {
    struct node *front = NULL;
    struct node *rear = NULL;

    printf("------------------------------------------------\n");
    printf("연결 리스트 큐 테스트 시작\n");
    printf("------------------------------------------------\n");

    addq(&front, &rear, 10);
    addq(&front, &rear, 20);
    addq(&front, &rear, 30);
    print_queue(front);

    printf("deleted: %d\n", delete(&front, &rear));
    printf("deleted: %d\n", delete(&front, &rear));
    print_queue(front);

    addq(&front, &rear, 40);
    print_queue(front);

    free_queue(&front, &rear);
    printf("------------------------------------------------\n");
    return 0;
}

/* 큐의 맨 뒤(rear)에 새 노드 추가 */
void addq(struct node **front, struct node **rear, int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        perror("malloc");
        exit(1);
    }
    new_node->data = data;
    new_node->next = NULL;

    if (*rear == NULL) {
        /* 큐가 비어 있던 경우 front와 rear 모두 새 노드를 가리킴 */
        *front = new_node;
        *rear = new_node;
    } else {
        (*rear)->next = new_node;
        *rear = new_node;
    }
    printf("added: %d\n", data);
}

/* 큐의 맨 앞(front)에서 노드 제거 후 값 반환 */
int delete(struct node **front, struct node **rear) {
    if (*front == NULL) {
        printf("큐가 비어 있습니다.\n");
        return -1;
    }

    struct node *target = *front;
    int val = target->data;
    *front = target->next;

    /* 마지막 노드를 삭제해 큐가 비게 된 경우 rear도 NULL로 갱신 */
    if (*front == NULL) {
        *rear = NULL;
    }

    free(target);
    return val;
}

void print_queue(struct node *front) {
    printf("현재 큐 (FRONT -> REAR): ");
    if (front == NULL) {
        printf("비어 있음\n");
        return;
    }
    struct node *curr = front;
    while (curr != NULL) {
        printf("%d", curr->data);
        if (curr->next != NULL) {
            printf(" -> ");
        }
        curr = curr->next;
    }
    printf("\n");
}

void free_queue(struct node **front, struct node **rear) {
    while (*front != NULL) {
        delete(front, rear);
    }
    *rear = NULL;
}
