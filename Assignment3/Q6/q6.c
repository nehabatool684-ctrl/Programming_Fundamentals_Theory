#include <stdio.h>
#include <stdlib.h>
typedef struct
{
    unsigned long long sum;
    unsigned long long a;
    unsigned long long b;
} Pair;

unsigned long long cube(unsigned long long n)
{
    return n * n * n;
}

int comparePairs(const void *first, const void *second)
{
    const Pair *p = (const Pair *)first;
    const Pair *q = (const Pair *)second;

    if (p->sum < q->sum)
        return -1;
    if (p->sum > q->sum)
        return 1;
    if (p->a < q->a)
        return -1;
    if (p->a > q->a)
        return 1;
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    if (N < 1)
    {
        printf("N must be 1 or more\n");
        return 1;
    }

    unsigned long long limit = 16; 
    Pair *pairs = NULL;
    size_t capacity = 0;
    int found = 0;

    while (found < N)
    {
        unsigned long long maxSum = cube(limit);
        unsigned long long a, b;
        size_t count = 0;
        size_t i;

        for (a = 1; a <= limit; a++)
        {
            for (b = a; b <= limit && cube(a) + cube(b) <= maxSum; b++)
            {
                if (count == capacity)
                {
                    capacity = (capacity == 0) ? 100 : capacity * 2;

                    Pair *temp = (Pair *)realloc(pairs, capacity * sizeof(Pair));
                    if (temp == NULL)
                    {
                        printf("Memory allocation failed\n");
                        free(pairs);
                        return 1;
                    }
                    pairs = temp;
                }

                pairs[count].sum = cube(a) + cube(b);
                pairs[count].a = a;
                pairs[count].b = b;
                count++;
            }
        }

        qsort(pairs, count, sizeof(Pair), comparePairs);

        found = 0;
        for (i = 0; i + 1 < count && found < N; i++)
        {
            if (pairs[i].sum == pairs[i + 1].sum)
            {
                found++;

                while (i + 1 < count && pairs[i].sum == pairs[i + 1].sum)
                    i++;
            }
        }

        if (found == N)
        {
            int rank = 0;

            for (i = 0; i + 1 < count && rank < N; i++)
            {
                if (pairs[i].sum == pairs[i + 1].sum)
                {
                    rank++;
                    printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                           rank, pairs[i].sum,
                           pairs[i].a, pairs[i].b,
                           pairs[i + 1].a, pairs[i + 1].b);

                    while (i + 1 < count && pairs[i].sum == pairs[i + 1].sum)
                        i++;
                }
            }
        }
        else
        {
            limit = limit * 2;
        }
    }

    free(pairs);
    return 0;
}
