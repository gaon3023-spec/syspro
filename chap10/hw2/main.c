#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

/* Enqueue a new value at the rear of the queue */
void addq(struct node *head, struct node *tail, int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        fprintf(stderr, "Error: malloc failed.\n");
        exit(1);
    }
    new_node->data = data;
    new_node->next = NULL;

    if (head->next == NULL) {
        head->next = new_node;
        tail->next = new_node;
    } else {
        tail->next->next = new_node;
        tail->next = new_node;
    }
}

/* Dequeue and return the front value from the queue */
int delete(struct node *head, struct node *tail) {
    if (head->next == NULL) {
        return -1;
    }
    struct node *temp = head->next;
    int val = temp->data;
    head->next = temp->next;
    if (head->next == NULL) {
        tail->next = NULL;
    }
    free(temp);
    return val;
}

int main(void) {
    struct node head, tail;
    head.data = 0;
    head.next = NULL;
    tail.data = 0;
    tail.next = NULL;

    char token[128];

    while (scanf("%127s", token) == 1) {
        char *endptr = NULL;
        long val = strtol(token, &endptr, 10);

        /* Check if token is a strictly positive integer (natural number) */
        if (*token != '\0' && *endptr == '\0' && val > 0 && val <= 2147483647L) {
            addq(&head, &tail, (int)val);
        } else {
            printf("Print queue\n");
            while (head.next != NULL) {
                int deleted = delete(&head, &tail);
                printf("%d\n", deleted);
            }
            break;
        }
    }

    return 0;
}
