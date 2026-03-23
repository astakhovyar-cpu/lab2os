#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4

int arr[1000];

typedef struct {
    int left;
    int right;
} Data;

void merge(int left, int mid, int right) {
    int temp[1000];
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] < arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= right)
        temp[k++] = arr[j++];

    for (i = left; i <= right; i++)
        arr[i] = temp[i];
}

void *merge_sort(void *arg) {
    Data *data = (Data *)arg;

    int left = data->left;
    int right = data->right;

    if (left >= right)
        return NULL;

    int mid = (left + right) / 2;

    pthread_t t1, t2;

    Data d1 = {left, mid};
    Data d2 = {mid + 1, right};

    pthread_create(&t1, NULL, merge_sort, &d1);
    pthread_create(&t2, NULL, merge_sort, &d2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    merge(left, mid, right);

    return NULL;
}

int main() {

    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    Data data = {0, n - 1};

    merge_sort(&data);

    printf("Sorted array:\n");

    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);

    printf("\n");

    return 0;
}