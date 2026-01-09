#include <stdio.h>
int binary(int a[], int size, int flag)
{
    int low, mid, high;
    low = 0;
    high = size - 1;
    mid = (high + low) / 2;
    while (low <= high)
    {
        mid = (high + low) / 2;
        if (flag == a[mid])
        {
            return mid;
        }
        else if (flag > a[mid])
        {
            low = mid + 1;
        }
        else if (flag < a[mid])
        {
            high = mid - 1;
        }
    }

    return -1;
}
int main()
{
    int arr[] = {5, 10, 15, 20, 25, 30, 35, 40, 45};
    int size = sizeof(arr) / sizeof(arr[1]);
    int flag;
    scanf("%d", &flag);
    int result = binary(arr, size, flag);
    if (result >= 0)
    {
        printf("The Element %d is found in the %d index of the array", flag, result);
    }
}