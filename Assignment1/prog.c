#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// 1. definition of the buffer size (it is fixed)
#define SIZE 10

// 2. structure definition of the buffer
typedef struct
{
    char buffer[SIZE];
    int head;
    int tail;
    int count;
} CircularBuffer;

// 3. initialization function
void init(CircularBuffer *cb)
{
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

// 4. a funcction to check if the buffer is full
bool isFull(CircularBuffer *cb)
{
    return cb->count == SIZE;
}

// 5. a funcction to check if the buffer is empty
bool isEmpty(CircularBuffer *cb)
{
    return cb->count == 0;
}

// 6. a function for write operations
void write(CircularBuffer *cb, char data)
{
    if (isFull(cb))
    {
        printf("\nbuffer overflow! can't write: %c\n", data);
        return;
    }
    cb->buffer[cb->head] = data;
    cb->head = (cb->head + 1) % SIZE; // Wrap around logic
    cb->count++;
}

// 6. a function for read operations
char read(CircularBuffer *cb)
{
    if (isEmpty(cb))
    {
        printf("\nbuffer underflow!\n");
        return '\0';
    }
    char data = cb->buffer[cb->tail];
    cb->tail = (cb->tail + 1) % SIZE;
    cb->count--;
    return data;
}

int main()
{
    CircularBuffer cb;
    init(&cb);

    char name[100];
    const char suffix[] = "CE-ESY";

    printf("enter your name: ");
    scanf("%s", name);

    // appending CE-ESY to the name
    strcat(name, suffix);
    printf("processing string: %s\n", name);

    // writing to buffer
    for (int i = 0; i < strlen(name); i++)
    {
        write(&cb, name[i]);
    }

    // reading back and printing
    printf("reading from buffer: ");
    while (!isEmpty(&cb))
    {
        printf("%c", read(&cb));
    }
    printf("\n");

    // final check
    if (isEmpty(&cb))
    {
        printf("buffer is empty.");
    }

    return 0;
}