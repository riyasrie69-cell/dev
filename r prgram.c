#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

typedef struct {
    int job_id;
    char doc_name[50];
    int pages;
} PrintJob;

PrintJob printerQueue[MAX];
int front = -1;
int rear = -1;

int isFull() {
    return rear == MAX - 1;
}

int isEmpty() {
    return front == -1 || front > rear;
}

void addJob() {
    if (isFull()) {
        printf("\n[OVERFLOW] Printer queue is full! Cannot accept new print jobs (Capacity: %d).\n", MAX);
        return;
    }

    PrintJob job;
    printf("\nEnter Job ID: ");
    scanf("%d", &job.job_id);
    printf("Enter Document Name: ");
    scanf(" %[^\n]", job.doc_name);
    printf("Enter Number of Pages: ");
    scanf("%d", &job.pages);

    if (isEmpty()) {
        front = 0;
        rear = 0;
    } else {
        rear++;
    }

    printerQueue[rear] = job;
    printf("Job [ID: %d, '%s', %d pages] added successfully.\n", job.job_id, job.doc_name, job.pages);
}

void processJob() {
    if (isEmpty()) {
        printf("\n[UNDERFLOW] Printer queue is empty! No jobs to process.\n");
        return;
    }

    PrintJob job = printerQueue[front];
    printf("\nProcessing and printing Job [ID: %d, Document: '%s', Pages: %d]...\n",
           job.job_id, job.doc_name, job.pages);

    front++;

    if (front > rear) {
        front = -1;
        rear = -1;
    }
}

void displayStatus() {
    if (isEmpty()) {
        printf("\nPrinter Status: 0 jobs waiting in the queue.\n");
        return;
    }

    int waitingCount = rear - front + 1;
    printf("\n--- PRINTER QUEUE STATUS ---\n");
    printf("Total jobs waiting: %d\n", waitingCount);
    printf("%-10s %-25s %-10s\n", "Job ID", "Document Name", "Pages");
    printf("---------------------------------------------\n");
    for (int i = front; i <= rear; i++) {
        printf("%-10d %-25s %-10d\n",
               printerQueue[i].job_id,
               printerQueue[i].doc_name,
               printerQueue[i].pages);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n======= PRINTER QUEUE SIMULATION (MAX: %d) =======\n", MAX);
        printf("1. Add Print Job\n");
        printf("2. Process Print Job (Delete)\n");
        printf("3. Display Waiting Jobs\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Exiting program.\n");
            break;
        }

        switch (choice) {
            case 1:
                addJob();
                break;
            case 2:
                processJob();
                break;
            case 3:
                displayStatus();
                break;
            case 4:
                printf("Exiting Printer Simulation. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please select an option between 1 and 4.\n");
        }
    }

    return 0;
}
