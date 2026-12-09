
#include <stdio.h>

int print_sharp(int num1)
{

    for (int i = 0; i < num1; i++)
    {
        printf("#");
    }

    printf("\n");

    return 0;
}

int main(void)
{
    int num;

    printf("数字を入力してください: ");
    scanf("%d", &num);
    print_sharp(num);
    return 0;
}
