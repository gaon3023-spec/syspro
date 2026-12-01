#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

/* Push a new value onto the top of the stack (dummy head node) */
void push(struct node *top, int data) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    if (new_node == NULL) {
        fprintf(stderr, "Error: malloc failed.\n");
        exit(1);
    }
    new_node->data = data;
    new_node->next = top->next;
    top->next = new_node;
}

/* Pop and return the top value from the stack */
int pop(struct node *top) {
    if (top->next == NULL) {
        return -1;
    }
    struct node *temp = top->next;
    int val = temp->data;
    top->next = temp->next;
    free(temp);
    return val;
}

int main(void) {
    struct node top;
    top.data = 0;
    top.next = NULL;

    char token[128];

    while (scanf("%127s", token) == 1) {
        char *endptr = NULL;
        long val = strtol(token, &endptr, 10);

        /* Check if token is a strictly positive integer (natural number) */
        if (*token != '\0' && *endptr == '\0' && val > 0 && val <= 2147483647L) {
            push(&top, (int)val);
        } else {
            printf("Print stack\n");
            while (top.next != NULL) {
                int popped = pop(&top);
                printf("%d\n", popped);
            }
            break;
        }
    }

    return 0;
}
