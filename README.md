I used two main pointers (head, tail) to determine where the next write operation should be, and the tail to determine the index we should read from next.
I used the modulo operator so the we circle the array when the last index is reached
We know if the buffer is full by checking count (number of unread characters), if count == SIZE then the buffer is full, if count == 0 then the buffer is empty and we can't make any read operations.
