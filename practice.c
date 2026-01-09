#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int fd[2];
    char msg[] = "Hello Child!";
    char buffer[50];

    // Create a pipe
    if (pipe(fd) == -1) {
        printf("Pipe creation failed\n");
        return 1;
    }

    pid_t id = fork();

    if (id < 0)
        printf("Fork failed\n");

    else if (id == 0) {
        // Child process - Receiver
        close(fd[1]);  // Close write end
        read(fd[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);
        close(fd[0]);
    }

    else {
        // Parent process - Sender
        close(fd[0]);  // Close read end
        write(fd[1], msg, strlen(msg) + 1);
        close(fd[1]);
    }

    return 0;
}

//Bi directional

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int p1[2], p2[2];
    char msg1[50], msg2[50] = "Happy ";

    pipe(p1);
    pipe(p2);

    pid_t id = fork();

    if (id == 0) {
        // Child process
        close(p1[1]);              // close write end of p1
        read(p1[0], msg1, sizeof(msg1)); // read from parent
        strcat(msg2, msg1);        // add "Happy " in front
        close(p1[0]);

        close(p2[0]);              // close read end of p2
        write(p2[1], msg2, strlen(msg2) + 1);
        close(p2[1]);
    }
    else {
        // Parent process
        close(p1[0]);              // close read end of p1
        printf("Enter a word: ");
        scanf("%s", msg1);
        write(p1[1], msg1, strlen(msg1) + 1);
        close(p1[1]);

        close(p2[1]);              // close write end of p2
        read(p2[0], msg2, sizeof(msg2));
        printf("Concatenated string: %s\n", msg2);
        close(p2[0]);
    }

    return 0;
}


#Shared memory

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <unistd.h>

#define SIZE 1024
Server:
int main() {
    key_t key = 126014035;  // same key for client
    int shmid = shmget(key, SIZE, 0666 | IPC_CREAT);
    char *str = (char *) shmat(shmid, NULL, 0);

    printf("Enter message for client (type 'exit' to stop):\n");
    while (1) {
        fgets(str, SIZE, stdin);
        if (strncmp(str, "exit", 4) == 0)
            break;
        sleep(1); // simulate waiting for client read
    }

    shmdt(str);
    return 0;
}

Client:

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <unistd.h>

#define SIZE 1024

int main() {
    key_t key = 126014035;  // same key as server
    int shmid = shmget(key, SIZE, 0666);
    char *str = (char *) shmat(shmid, NULL, 0);

    while (1) {
        if (strncmp(str, "exit", 4) == 0)
            break;
        printf("Data from server: %s\n", str);
        sleep(1);
    }

    shmdt(str);
    shmctl(shmid, IPC_RMID, NULL); // remove shared memory
    return 0;
}



#MESSAGE QUEUE

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg {
    long type;
    float amount;
} m;

int main() {
    key_t key = 126014035;
    int msgid = msgget(key, 0666 | IPC_CREAT);

    while (1) {
        printf("Enter message type and amount (0 to stop): ");
        scanf("%ld", &m.type);
        if (m.type == 0) break;
        scanf("%f", &m.amount);
        msgsnd(msgid, &m, sizeof(m.amount), 0);
        printf("Sent: Type %ld  Amount %.2f\n", m.type, m.amount);
    }
    return 0;
}


Receiver::

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct msg {
    long type;
    float amount;
} m;

int main() {
    key_t key = 126014035;
    int msgid = msgget(key, 0666 | IPC_CREAT);

    while (1) {
        long t;
        printf("Enter message type to receive (0 to stop): ");
        scanf("%ld", &t);
        if (t == 0) break;

        if (msgrcv(msgid, &m, sizeof(m.amount), t, 0) != -1)
            printf("Received: Type %ld  Amount %.2f\n", m.type, m.amount);
        else
            printf("No message with type %ld\n", t);
    }

    msgctl(msgid, IPC_RMID, NULL); // cleanup
    return 0;
}


#FCFS Scheduling

#include <stdio.h>

struct Process {
    int id, arrival, burst, completion, turnaround, waiting;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("\nProcess %d\n", p[i].id);
        printf("Arrival time: ");
        scanf("%d", &p[i].arrival);
        printf("Burst time: ");
        scanf("%d", &p[i].burst);
    }

    // Sort by arrival time
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].arrival > p[j + 1].arrival) {
                struct Process temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }

    // FCFS calculations
    p[0].completion = p[0].arrival + p[0].burst;
    p[0].turnaround = p[0].completion - p[0].arrival;
    p[0].waiting = p[0].turnaround - p[0].burst;

    for (int i = 1; i < n; i++) {
        p[i].completion = p[i - 1].completion + p[i].burst;
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    // Output table
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);

    // Averages
    float avg_tat = 0, avg_wt = 0;
    for (int i = 0; i < n; i++) {
        avg_tat += p[i].turnaround;
        avg_wt += p[i].waiting;
    }

    printf("\nAverage Turnaround Time: %.2f", avg_tat / n);
    printf("\nAverage Waiting Time: %.2f\n", avg_wt / n);

    return 0;
}

#SJF non preemeptive

#include <stdio.h>

struct Process {
    int id, at, bt, ct, tat, wt;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("\nProcess %d\nArrival time: ", p[i].id);
        scanf("%d", &p[i].at);
        printf("Burst time: ");
        scanf("%d", &p[i].bt);
    }

    // Sort by arrival time, then burst time (SJF)
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].at > p[j + 1].at ||
               (p[j].at == p[j + 1].at && p[j].bt > p[j + 1].bt)) {
                struct Process t = p[j];
                p[j] = p[j + 1];
                p[j + 1] = t;
            }

    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].at) time = p[i].at;  // idle time
        time += p[i].bt;
        p[i].ct = time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);

    float avgTAT = 0, avgWT = 0;
    for (int i = 0; i < n; i++) {
        avgTAT += p[i].tat;
        avgWT += p[i].wt;
    }
    printf("\nAverage Turnaround Time: %.2f\n", avgTAT / n);
    printf("Average Waiting Time: %.2f\n", avgWT / n);

    // Gantt chart
    printf("\nGantt Chart:\n-------------------------------------------------\n");
    time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].at) {
            printf("| Idle(%d-%d) ", time, p[i].at);
            time = p[i].at;
        }
        printf("| P%d(%d-%d) ", p[i].id, time, time + p[i].bt);
        time += p[i].bt;
    }
    printf("|\n-------------------------------------------------\n");

    return 0;
}


#SRTF

#include <stdio.h>
#include <limits.h>

struct Process {
    int id, at, bt, rt, ct, tat, wt;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("\nProcess %d\nArrival time: ", p[i].id);
        scanf("%d", &p[i].at);
        printf("Burst time: ");
        scanf("%d", &p[i].bt);
        p[i].rt = p[i].bt;
    }

    int completed = 0, time = 0, min_rt, shortest = -1;
    while (completed < n) {
        shortest = -1;
        min_rt = INT_MAX;

        for (int i = 0; i < n; i++)
            if (p[i].at <= time && p[i].rt > 0 && p[i].rt < min_rt) {
                min_rt = p[i].rt;
                shortest = i;
            }

        if (shortest == -1) { time++; continue; } // CPU idle

        p[shortest].rt--;
        time++;

        if (p[shortest].rt == 0) {
            completed++;
            p[shortest].ct = time;
            p[shortest].tat = p[shortest].ct - p[shortest].at;
            p[shortest].wt = p[shortest].tat - p[shortest].bt;
        }
    }

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    float avgTAT = 0, avgWT = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
        avgTAT += p[i].tat;
        avgWT += p[i].wt;
    }

    printf("\nAverage Turnaround Time: %.2f\n", avgTAT / n);
    printf("Average Waiting Time: %.2f\n", avgWT / n);

    // Gantt Chart
    printf("\nGantt Chart (approx):\n--------------------------------\n");
    time = 0;
    for (int i = 0; i < n; i++)
        printf("| P%d ", p[i].id);
    printf("|\n--------------------------------\n");

    return 0;
}

#Round Robin preemeptive

#include <stdio.h>

struct Process {
    int id, at, bt, rt, ct, tat, wt;
};

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Process %d Arrival & Burst: ", p[i].id);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].rt = p[i].bt;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int time = 0, done;
    printf("\nGantt Chart:\n");

    while (1) {
        done = 1;
        for (int i = 0; i < n; i++) {
            if (p[i].rt > 0 && p[i].at <= time) {
                done = 0;
                if (p[i].rt > tq) {
                    printf("| P%d(%d-%d) ", p[i].id, time, time + tq);
                    time += tq;
                    p[i].rt -= tq;
                } else {
                    printf("| P%d(%d-%d) ", p[i].id, time, time + p[i].rt);
                    time += p[i].rt;
                    p[i].rt = 0;
                    p[i].ct = time;
                }
            }
        }
        if (done) break;
    }

    // Table
    printf("|\n\nP\tAT\tBT\tCT\tTAT\tWT\n");
    float avgTAT = 0, avgWT = 0;
    for (int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
        avgTAT += p[i].tat;
        avgWT += p[i].wt;
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage Turnaround Time: %.2f\n", avgTAT / n);
    printf("Average Waiting Time: %.2f\n", avgWT / n);

    return 0;
}


#PETERSON

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int flag[2] = {0, 0};
int turn;
int shared = 0;

void* process(void* arg) {
    int id = *(int*)arg;
    int other = 1 - id;

    for (int i = 0; i < 5; i++) {
        // Entry Section
        flag[id] = 1;
        turn = other;
        while (flag[other] && turn == other);

        // Critical Section
        printf("Process %d in critical section | Shared = %d → %d\n",
               id, shared, ++shared);
        sleep(1);

        // Exit Section
        flag[id] = 0;

        // Remainder Section
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1 = 0, id2 = 1;

    pthread_create(&t1, NULL, process, &id1);
    pthread_create(&t2, NULL, process, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("\nFinal value of shared variable: %d\n", shared);
    return 0;
}


# N PRODUCER M CONSUMER

comon.h
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SIZE 5
#define KEY 1234

struct Shared {
    int buffer[SIZE];
    int in, out;
    int full, empty;
    int mutex; // 1 = unlocked, 0 = locked
};




#include "common.h"

int main() {
    int shmid = shmget(KEY, sizeof(struct Shared), 0666 | IPC_CREAT);
    struct Shared *shm = (struct Shared*) shmat(shmid, NULL, 0);

    // Initialize only once (first process creates shared mem)
    if (shm->empty == 0 && shm->full == 0 && shm->mutex == 0) {
        shm->in = 0;
        shm->out = 0;
        shm->full = 0;
        shm->empty = SIZE;
        shm->mutex = 1;
    }

    int item, choice;
    printf("=== PRODUCER TERMINAL ===\n");

    while (1) {
        printf("\n1. Produce\n2. Show Buffer\n3. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (shm->mutex == 1 && shm->empty > 0) {
                shm->mutex = 0; // lock
                printf("Enter item: ");
                scanf("%d", &item);
                shm->buffer[shm->in] = item;
                shm->in = (shm->in + 1) % SIZE;
                shm->full++;
                shm->empty--;
                printf("Produced %d | full=%d empty=%d\n", item, shm->full, shm->empty);
                shm->mutex = 1; // unlock
            } else {
                printf("Buffer full or locked, try later.\n");
            }
        }
        else if (choice == 2) {
            printf("\nBuffer: ");
            for (int i = 0; i < shm->full; i++) {
                int idx = (shm->out + i) % SIZE;
                printf("%d ", shm->buffer[idx]);
            }
            printf("\nFull=%d Empty=%d\n", shm->full, shm->empty);
        }
        else if (choice == 3) break;
        else printf("Invalid choice.\n");
    }

    shmdt(shm);
    return 0;
}


#include "common.h"

int main() {
    int shmid = shmget(KEY, sizeof(struct Shared), 0666);
    struct Shared *shm = (struct Shared*) shmat(shmid, NULL, 0);

    int choice;
    printf("=== CONSUMER TERMINAL ===\n");

    while (1) {
        printf("\n1. Consume\n2. Show Buffer\n3. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            if (shm->mutex == 1 && shm->full > 0) {
                shm->mutex = 0; // lock
                int item = shm->buffer[shm->out];
                shm->out = (shm->out + 1) % SIZE;
                shm->full--;
                shm->empty++;
                printf("Consumed %d | full=%d empty=%d\n", item, shm->full, shm->empty);
                shm->mutex = 1; // unlock
            } else {
                printf("Buffer empty or locked, try later.\n");
            }
        }
        else if (choice == 2) {
            printf("\nBuffer: ");
            for (int i = 0; i < shm->full; i++) {
                int idx = (shm->out + i) % SIZE;
                printf("%d ", shm->buffer[idx]);
            }
            printf("\nFull=%d Empty=%d\n", shm->full, shm->empty);
        }
        else if (choice == 3) break;
        else printf("Invalid choice.\n");
    }

    shmdt(shm);
    return 0;
}


#READER WRITER 

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define KEY 3415
#define SIZE 1024

struct Shared {
    char data[SIZE];
    int readcount;
    int write; // 0 = free, 1 = writer active
};


#include "common.h"

int main() {
    int shmid = shmget(KEY, sizeof(struct Shared), 0666 | IPC_CREAT);
    struct Shared *shm = (struct Shared*) shmat(shmid, NULL, 0);

    if (shm->readcount == 0 && shm->write == 0)
        shm->write = 0; // initialize shared variables

    printf("\n=== WRITER (PID: %d) ===\n", getpid());

    // Check if another writer or reader is active
    while (shm->write == 1 || shm->readcount > 0) {
        printf("Writer waiting... Readers=%d\n", shm->readcount);
        sleep(1);
    }

    shm->write = 1; // Writer enters

    char msg[SIZE];
    printf("Enter message to write: ");
    getchar(); // clear input buffer
    fgets(msg, SIZE, stdin);

    snprintf(shm->data, SIZE, "%s", msg);
    printf("Writer wrote: %s", shm->data);

    sleep(2);
    shm->write = 0; // Writer leaves

    printf("\nWriter %d done writing.\n", getpid());

    shmdt(shm);
    return 0;
}

reader.c

#include "common.h"

int main() {
    int shmid = shmget(KEY, sizeof(struct Shared), 0666 | IPC_CREAT);
    struct Shared *shm = (struct Shared*) shmat(shmid, NULL, 0);

    printf("\n=== READER (PID: %d) ===\n", getpid());

    // Wait if a writer is active
    while (shm->write == 1) {
        printf("Reader waiting... (Writer active)\n");
        sleep(1);
    }
    
    shm->readcount++;
    printf("Reader %d is reading...\n", getpid());
    printf("Data read: %s", shm->data);

    sleep(2);
    shm->readcount--;
    printf("\nReader %d done reading.\n", getpid());

    shmdt(shm);
    return 0;
}


#RPRODUCER CONSuMER


#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define M 3   // producers
#define N 2   // consumers
#define BS 5  // buffer size

int buffer[BS];
int in = 0, out = 0;

pthread_mutex_t mutex;
sem_t empty, full;

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 8; i++) {
        int item = rand() % 100;

        sem_wait(&empty);             // wait for empty slot
        pthread_mutex_lock(&mutex);   // lock buffer

        buffer[in] = item;
        in = (in + 1) % BS;
        printf("Producer %d produced %d\n", id, item);

        pthread_mutex_unlock(&mutex); // unlock buffer
        sem_post(&full);              // signal full slot
        sleep(1);
    }
    return NULL; 
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 12; i++) {
        sem_wait(&full);              // wait for full slot
        pthread_mutex_lock(&mutex);   // lock buffer

        int item = buffer[out];
        out = (out + 1) % BS;
        printf("Consumer %d consumed %d\n", id, item);

        pthread_mutex_unlock(&mutex); // unlock buffer
        sem_post(&empty);             // signal empty slot
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t prod[M], cons[N];
    int pr_id[M], cn_id[N];

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BS);
    sem_init(&full, 0, 0);

    // create producers
    for (int i = 0; i < M; i++) {
        pr_id[i] = i + 1;
        pthread_create(&prod[i], NULL, producer, &pr_id[i]);
    }

    // create consumers
    for (int i = 0; i < N; i++) {
        cn_id[i] = i + 1;
        pthread_create(&cons[i], NULL, consumer, &cn_id[i]);
    }

    // wait for all threads
    for (int i = 0; i < M; i++) pthread_join(prod[i], NULL);
    for (int i = 0; i < N; i++) pthread_join(cons[i], NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("\nDone Producer-Consumer :)\n");
    return 0;
}
