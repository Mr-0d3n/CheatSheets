#include <stdio.h>

long long fibonacci_loop(int n)
{
    long long a = 0;
    long long b = 1;

    for (int i = 0; i < n; i++)
    {
        long long temp = a + b;
        a = b;
        b = temp;
    }

    return a;
}

long long fibonacci_recursive(int n)
{
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;

    return fibonacci_recursive(n - 1) + fibonacci_recursive(n - 2);
}

int main(void)
{
    int n;

    printf("nを入力してください: ");

    if (scanf("%d", &n) != 1 || n < 0)
    {
        return 0;
    }

    printf("ループ版: %lld\n", fibonacci_loop(n));
    printf("再帰版: %lld\n", fibonacci_recursive(n));

    return 0;
}