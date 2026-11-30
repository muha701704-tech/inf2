#include <stdio.h>

char memory[65536];
char data[256 * 1024];

void text(char s[])
{
    int i;
    for (i = 0; s[i] != '\0'; i++)
        putchar((unsigned char)s[i]);
}

void code(char a[], int k, char cpu[])
{
    int i, j = 0;
    for (i = k - 1; i >= 0; i--)
    {
        putchar((a[i] - '0' + cpu[j]) % 10 + '0');
        j++;
        if (cpu[j] == '\0')
            j = 0;
    }
    putchar('\n');
}

int main(void)
{
    char home[] = "Core 5 210H";
    char cpu[128], a[20];
    int c, i, k = 0, n = 0, m = 0, l1 = 48;
    unsigned long sum = 0, s;

    setbuf(stdin, NULL);
    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (m == 127 || c < 32 || c > 126)
        {
            text("Ошибка модели CPU\n");
            return 1;
        }
        cpu[m++] = c;
    }
    if (m == 0 || c == EOF)
    {
        text("Ошибка модели CPU\n");
        return 1;
    }
    cpu[m] = '\0';

    c = getchar();
    if (c < '0' || c > '9')
    {
        text("Ошибка N\n");
        return 1;
    }
    while (c != '\n' && c != EOF)
    {
        if (c < '0' || c > '9')
        {
            text("Ошибка N\n");
            return 1;
        }
        n = n * 10 + c - '0';
        if (n > 100000)
        {
            text("Ошибка N\n");
            return 1;
        }
        c = getchar();
    }
    if (n == 0)
    {
        text("Ошибка N\n");
        return 1;
    }
    for (i = 1; i <= n; i++)
    {
        sum += i;
        memory[i % 65536] = i % 256;
        data[i % (256 * 1024)] = (sum + i) % 256;
    }
    for (i = n + 1; i <= 256 * 1024; i++)
        data[i % (256 * 1024)] = (sum + i) % 256;

    if (256 > l1)
        text("Массив data больше L1 домашнего CPU\n");

    s = sum;
    do
    {
        a[k++] = s % 10 + '0';
        s /= 10;
    } while (s != 0);
    a[k] = '\0';

    text("Сумма: ");
    for (i = k - 1; i >= 0; i--)
        putchar(a[i]);
    putchar('\n');

    text("Код домашнего CPU: ");
    code(a, k, home);
    text("Код текущего CPU: ");
    code(a, k, cpu);

    i = 0;
    while (cpu[i] == home[i] && home[i] != '\0')
        i++;
    if (cpu[i] == home[i])
        text("Модель CPU совпадает\n");
    else
        text("Модель CPU не совпадает\n");
    return 0;
}
