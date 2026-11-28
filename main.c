#include <stdio.h>
#include "Classes/Non-Generics/IntStack/IntStack.h"

int main(void)
{
    IntStack s;
    IntStackNew(&s);

    for (int i = 0; i < 5; i++)
    {
        IntStackPush(&s, i);
    }

    while (!IntStackIsEmpty(&s))
    {
        printf("%d\n", IntStackTop(&s));
        IntStackPop(&s);
    }

    IntStackDispose(&s);

    return 0;
}
