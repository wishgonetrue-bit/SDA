#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUF_CAPACITY 8
#define LINE_SIZE 256

//     Queue (circular array)

typedef struct {
    char data[BUF_CAPACITY];
    int head;       // індекс першого (найстарішого) символу
    int tail;       // індекс, куди запишеться наступний
    int count;
} Queue;

void init(Queue *q)
{
    q->head = 0;
    q->tail = 0;
    q->count = 0;
}

bool is_empty(Queue *q)
{
    return q->count == 0;
}

bool is_full(Queue *q)
{
    return q->count == BUF_CAPACITY;
}

int enqueue(Queue *q, char ch)
{
    if (is_full(q))
        return EXIT_FAILURE;

    q->data[q->tail] = ch;
    q->tail = (q->tail + 1) % BUF_CAPACITY;   // після кінця масиву - знову 0
    q->count++;
    return EXIT_SUCCESS;
}

int dequeue(Queue *q, char *ch)
{
    if (is_empty(q))
        return EXIT_FAILURE;

    *ch = q->data[q->head];
    q->head = (q->head + 1) % BUF_CAPACITY;
    q->count--;
    return EXIT_SUCCESS;
}

int peek_front(Queue *q, char *ch)
{
    if (is_empty(q))
        return EXIT_FAILURE;

    *ch = q->data[q->head];
    return EXIT_SUCCESS;
}

void print_queue(Queue *q)
{
    printf("[");
    for (int i = 0; i < q->count; i++)
        printf("%c", q->data[(q->head + i) % BUF_CAPACITY]);
    printf("] %d/%d\n", q->count, BUF_CAPACITY);
}

void clear(Queue *q)
{
    init(q);        // пам'ять не виділялась, тому просто скидаємо
}

//     Keyboard buffer (task logic)

void type_text(Queue *q, const char *text)
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (enqueue(q, text[i]) == EXIT_FAILURE)
            printf("Buffer overflow: '%c' rejected\n", text[i]);
    }
}

void read_chars(Queue *q, int k)
{
    char ch;
    int i = 0;

    printf("Read: ");
    while (i < k && dequeue(q, &ch) == EXIT_SUCCESS)
    {
        printf("%c", ch);
        i++;
    }
    printf("\n");

    if (i < k)
        printf("ERR: dequeue: buffer is empty (read %d of %d)\n", i, k);
}

int main(void)
{
    Queue q;
    init(&q);
    char line[LINE_SIZE];

    printf("Keyboard buffer, size = %d\n", BUF_CAPACITY);
    printf("w <text> - type, r <k> - read, p - print, q - quit\n");

    while (1)
    {
        printf("> ");
        if (fgets(line, LINE_SIZE, stdin) == NULL)
            break;
        line[strcspn(line, "\n")] = '\0';

        if (line[0] == 'w' && line[1] == ' ')
            type_text(&q, line + 2);
        else if (line[0] == 'r')
            read_chars(&q, atoi(line + 1));
        else if (strcmp(line, "p") == 0)
            print_queue(&q);
        else if (strcmp(line, "q") == 0)
            break;
        else
            printf("Unknown command\n");
    }

    printf("Buffer at the end: ");
    print_queue(&q);
    clear(&q);

    return EXIT_SUCCESS;
}
