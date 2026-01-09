#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define THREAD_COUNT 3

typedef struct {
    int id, priority;
} ThreadInfo;

void* thread_task(void *arg) {
    ThreadInfo* info = (ThreadInfo*)arg;
    int i = 0, j = 0;

    for (i = 0; i < 5; i++) {
        printf("Thread %d running with priority %d\n", info->id, info->priority);
        for (j = 0; j < info->priority; j++) {
            printf("--> Thread %d executing slice %d\n", info->id, j + 1);
            usleep(200000); // 0.2 sec
        }
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[THREAD_COUNT];
    ThreadInfo infos[THREAD_COUNT];

    infos[0].id = 1;
    infos[1].id = 2;
    infos[2].id = 3;

    infos[0].priority = 3;
    infos[1].priority = 2;
    infos[2].priority = 1;

    int i = 0;
    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, thread_task, (void*)&infos[i]);
    }

    for (i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("\nAll threads finished Execution\n");
    return 0;

}



#PAEG REPLACEMNT 

#include <stdio.h>

int findLRU(int time[], int n) {
    int min = time[0], pos = 0;
    for (int i = 1; i < n; i++)
        if (time[i] < min) { min = time[i]; pos = i; }
    return pos;
}

int findOptimal(int pages[], int frames[], int n, int nf, int index) {
    int pos = -1, farthest = index;
    for (int i = 0; i < nf; i++) {
        int j;
        for (j = index; j < n; j++) {
            if (frames[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    pos = i;
                }
                break;
            }
        }
        if (j == n) return i; // frame not used again
    }
    return (pos == -1) ? 0 : pos;
}

void display(int frames[], int nf) {
    for (int i = 0; i < nf; i++)
        if (frames[i] != -1) printf("%d ", frames[i]);
        else printf("- ");
    printf("\n");
}

void FIFO(int pages[], int n, int nf) {
    int frames[10], count = 0, faults = 0;
    for (int i = 0; i < nf; i++) frames[i] = -1;

    printf("\n--- FIFO ---\n");
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < nf; j++)
            if (frames[j] == pages[i]) found = 1;
        if (!found) {
            frames[count % nf] = pages[i];
            count++;
            faults++;
        }
        display(frames, nf);
    }
    printf("Page Faults = %d\n", faults);
}

void LRU(int pages[], int n, int nf) {
    int frames[10], time[10], count = 0, faults = 0;
    for (int i = 0; i < nf; i++) frames[i] = -1;

    printf("\n--- LRU ---\n");
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < nf; j++)
            if (frames[j] == pages[i]) { found = 1; time[j] = ++count; }

        if (!found) {
            int pos = -1;
            for (int j = 0; j < nf; j++)
                if (frames[j] == -1) { pos = j; break; }
            if (pos == -1) pos = findLRU(time, nf);
            frames[pos] = pages[i];
            time[pos] = ++count;
            faults++;
        }
        display(frames, nf);
    }
    printf("Page Faults = %d\n", faults);
}

void Optimal(int pages[], int n, int nf) {
    int frames[10], faults = 0;
    for (int i = 0; i < nf; i++) frames[i] = -1;

    printf("\n--- OPTIMAL ---\n");
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < nf; j++)
            if (frames[j] == pages[i]) found = 1;
        if (!found) {
            int pos = -1;
            for (int j = 0; j < nf; j++)
                if (frames[j] == -1) { pos = j; break; }
            if (pos == -1) pos = findOptimal(pages, frames, n, nf, i + 1);
            frames[pos] = pages[i];
            faults++;
        }
        display(frames, nf);
    }
    printf("Page Faults = %d\n", faults);
}

int main() {
    int n, nf;
    printf("Enter number of pages: ");
    scanf("%d", &n);
    int pages[n];
    printf("Enter page reference string: ");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &nf);

    FIFO(pages, n, nf);
    LRU(pages, n, nf);
    Optimal(pages, n, nf);
    return 0;
}


################

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <string.h>
#include <sys/wait.h>
#include <stdbool.h>
