#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void FCFS(int arr[], int n, int head) 
{
    int total = 0;
    printf("\nFCFS Sequence: %d ", head);
    for (int i = 0; i < n; i++) 
    {
        printf("-> %d ", arr[i]);
        total += abs(arr[i] - head);
        head = arr[i];
    }
    printf("\nTotal Head Movement = %d\n", total);
}

void SSTF(int arr[], int n, int head) 
{
    int total = 0, completed[n], count = 0;
    for (int i = 0; i < n; i++) 
        completed[i] = 0;

    printf("\nSSTF Sequence: %d ", head);
    while (count < n) {
        int min = 1e9, pos = -1;
        for (int i = 0; i < n; i++) 
        {
            if (!completed[i]) 
            {
                int diff = abs(arr[i] - head);
                if (diff < min) 
                {
                    min = diff;
                    pos = i;
                }
            }
        }
        completed[pos] = 1;
        total += abs(arr[pos] - head);
        head = arr[pos];
        printf("-> %d ", arr[pos]);
        count++;
    }
    printf("\nTotal Head Movement = %d\n", total);
}

void SCAN(int arr[], int n, int head, int disk_size, int direction) 
{
    int total = 0;
    int left[n], right[n], l = 0, r = 0;
    for (int i = 0; i < n; i++) 
    {
        if (arr[i] < head)
            left[l++] = arr[i];
        else
            right[r++] = arr[i];
    }
    left[l++] = 0;         // end of disk
    right[r++] = disk_size - 1;

    // Sort
    for (int i = 0; i < l - 1; i++)
        for (int j = i + 1; j < l; j++)
            if (left[i] > left[j]) 
            {
                int temp = left[i];
                left[i] = left[j];
                left[j] = temp;
            }
    for (int i = 0; i < r - 1; i++)
        for (int j = i + 1; j < r; j++)
            if (right[i] > right[j]) 
            {
                int temp = right[i];
                right[i] = right[j];
                right[j] = temp;
            }

    printf("\nSCAN Sequence: %d ", head);
    if (direction == 1) 
    { // moving right
        for (int i = 0; i < r; i++) 
        {
            printf("-> %d ", right[i]);
            total += abs(right[i] - head);
            head = right[i];
        }
        for (int i = l - 1; i >= 0; i--) 
        {
            printf("-> %d ", left[i]);
            total += abs(left[i] - head);
            head = left[i];
        }
    } 
    else 
    {
        for (int i = l - 1; i >= 0; i--) 
        {
            printf("-> %d ", left[i]);
            total += abs(left[i] - head);
            head = left[i];
        }
        for (int i = 0; i < r; i++) 
        {
            printf("-> %d ", right[i]);
            total += abs(right[i] - head);
            head = right[i];
        }
    }
    printf("\nTotal Head Movement = %d\n", total);
}



int main() 
{
    int n, head, disk_size, direction;
    printf("Enter number of requests: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter request sequence: ");
    for (int i = 0; i < n; i++) 
        scanf("%d", &arr[i]);
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter disk size: ");
    scanf("%d", &disk_size);
    printf("Enter head direction (1 for right, 0 for left): ");
    scanf("%d", &direction);

    FCFS(arr, n, head);
    SSTF(arr, n, head);
    SCAN(arr, n, head, disk_size, direction);


    return 0;
}


#simpel









#include <stdio.h>
#include <stdlib.h>

void FCFS(int req[], int n, int head) {
    int total = 0;
    printf("\n--- FCFS ---\n%d", head);
    for (int i = 0; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }
    printf("\nTotal Head Movement = %d\n", total);
}

void SSTF(int req[], int n, int head) {
    int done[n], total = 0;
    for (int i = 0; i < n; i++) done[i] = 0;

    printf("\n--- SSTF ---\n%d", head);
    for (int count = 0; count < n; count++) {
        int pos = -1, min = 9999;
        for (int i = 0; i < n; i++) {
            if (!done[i] && abs(req[i] - head) < min) {
                min = abs(req[i] - head);
                pos = i;
            }
        }
        done[pos] = 1;
        total += abs(req[pos] - head);
        head = req[pos];
        printf(" -> %d", head);
    }
    printf("\nTotal Head Movement = %d\n", total);
}

void SCAN(int req[], int n, int head, int size, int dir) {
    int left[50], right[50], l = 0, r = 0, total = 0;

    if (dir == 1) right[r++] = size - 1;
    else left[l++] = 0;

    for (int i = 0; i < n; i++) {
        if (req[i] < head)
            left[l++] = req[i];
        else
            right[r++] = req[i];
    }

    // Sort left
    for (int i = 0; i < l - 1; i++)
        for (int j = i + 1; j < l; j++)
            if (left[i] > left[j]) {
                int temp = left[i];
                left[i] = left[j];
                left[j] = temp;
            }

    // Sort right
    for (int i = 0; i < r - 1; i++)
        for (int j = i + 1; j < r; j++)
            if (right[i] > right[j]) {
                int temp = right[i];
                right[i] = right[j];
                right[j] = temp;
            }

    printf("\n--- SCAN ---\n%d", head);

    if (dir == 1) { // moving right
        for (int i = 0; i < r; i++) {
            total += abs(head - right[i]);
            head = right[i];
            printf(" -> %d", head);
        }
        for (int i = l - 1; i >= 0; i--) {
            total += abs(head - left[i]);
            head = left[i];
            printf(" -> %d", head);
        }
    } else { // moving left
        for (int i = l - 1; i >= 0; i--) {
            total += abs(head - left[i]);
            head = left[i];
            printf(" -> %d", head);
        }
        for (int i = 0; i < r; i++) {
            total += abs(head - right[i]);
            head = right[i];
            printf(" -> %d", head);
        }
    }

    printf("\nTotal Head Movement = %d\n", total);
}

int main() {
    int n, head, size, dir;
    printf("Enter number of requests: ");
    scanf("%d", &n);
    int req[n];
    printf("Enter request sequence: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &req[i]);
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter disk size: ");
    scanf("%d", &size);
    printf("Enter direction (1 = right, 0 = left): ");
    scanf("%d", &dir);

    FCFS(req, n, head);
    SSTF(req, n, head);
    SCAN(req, n, head, size, dir);
    return 0;
}
