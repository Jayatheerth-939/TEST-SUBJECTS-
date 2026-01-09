#include <stdio.h>
int bubble(int a[], int n)
{
    int temp;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (a[j] > a[j + 1])
            {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}
int printarray(int a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");
}
int main()
{
    int a[10] = {34, 7, 89, 12, 56, 23, 91, 4, 68, 15};
    int n = sizeof(a) / sizeof(a[0]);

    printarray(a, n);
    bubble(a, n);
    printarray(a, n);
}
