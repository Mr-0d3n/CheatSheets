#include <stdio.h>

void StrSwap(char **str1, char **str2)
{
    char *tmp = *str1;
    *str1 = *str2;
    *str2 = tmp;
}

int main(void)
{
    char *str1 = "Hello";
    char *str2 = "World";

    printf("str1 = %s\n", str1);
    printf("str2 = %s\n", str2);

    StrSwap(&str1, &str2);

    printf("str1 = %s\n", str1);
    printf("str2 = %s\n", str2);

    return 0;
}