#include <stdio.h>
#include "Classes/Classes.h"

int main(void)
{
    Stack s;
    StackNew(&s, sizeof(int), NULL);

    for (int i = 0; i < 5; i++)
    {
        StackPush(&s, &i);
    }

    while (!StackIsEmpty(&s))
    {
        printf("%d\n", *(int *)StackTop(&s));
        StackPop(&s);
    }

    StackDispose(&s);

    return 0;
}
