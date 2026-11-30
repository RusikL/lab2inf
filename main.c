#include <stdio.h>
#include <string.h>

#define SIZE 65536
#define DATA_SIZE (256 * 1024)

char memory[SIZE];
char data[DATA_SIZE];

int read_line(char str[], int size)
{
    int c, i = 0;
    c = getchar();
    while (c != '\n' && c != EOF) {
        if (i >= size - 1)
            return 0;
        str[i] = c;
        i++;
        c = getchar();
    }
    str[i] = '\0';
    return i > 0;
}

int read_number(int max)
{
    int c, n = 0, count = 0;
    c = getchar();
    while (c != '\n' && c != EOF) {
        if (c < '0' || c > '9')
            return -1;
        n = n * 10 + c - '0';
        if (n > max)
            return -1;
        count++;
        c = getchar();
    }
    if (count == 0)
        return -1;
    return n;
}

void print_sum(double sum, int key)
{
    char digits[12];
    int i = 0, digit;
    while (sum >= 1) {
        /* The quotient fits into int: at most 500005000. */
        digit = sum - (int)(sum / 10) * 10.0;
        digits[i] = '0' + digit;
        i++;
        sum = (int)(sum / 10);
    }
    if (i == 0) {
        digits[0] = '0';
        i = 1;
    }
    while (i > 0) {
        i--;
        putchar('0' + (digits[i] - '0' + key) % 10);
    }
    putchar('\n');
}

int main(void)
{
    char home[128], model[128];
    int n, l1, i, check = 0, remainder = 0;
    double sum = 0;
    setbuf(stdin, NULL);

    if (!read_line(home, 128) || !read_line(model, 128)) {
        puts("Input error");
        return 1;
    }
    l1 = read_number(255);
    n = read_number(100000);
    if (l1 <= 0 || n < 0) {
        puts("Input error or L1 >= 256 KB");
        return 1;
    }
    for (i = 1; i <= n; i++) {
        sum += i;
        memory[i % SIZE] = i % 256;
        remainder = (remainder + i) % 256;
        data[i % DATA_SIZE] = (remainder + i) % 256;
    }
    /* Access all 256 KB, even for small N. */
    for (i = n + 1; i <= DATA_SIZE; i++)
        data[i % DATA_SIZE] = i % 256;
    for (i = 0; i < DATA_SIZE; i++)
        check += (data[i] + 256) % 256;
    for (i = 0; i < SIZE; i++)
        check += (memory[i] + 256) % 256;

    print_sum(sum, 0);
    print_sum(sum, home[0]);
    print_sum(sum, model[0]);
    if (strcmp(home, model) == 0)
        puts("CPU model matches");
    else
        puts("CPU model differs");
    puts("Memory checksum:");
    print_sum(check, 0);
    return 0;
}
