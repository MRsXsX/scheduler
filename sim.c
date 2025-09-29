#include "utils.h"
#define MAX_SIZE 256
typedef struct {
    Process *arr[MAX_SIZE];
    int front;
    int back;
    int size;
} Queue;
void initializeQueue(Queue *q){
    q->front = 0;
    q->back = -1;
    q->size = 0;
}
bool isEmpty(Queue *q){
    return q->size == 0;
}
void enqueue(Queue *q, Process *val){
    
    
    q->back = (q->back + 1) % MAX_SIZE;
    q->arr[q->back]=val;
    q->size++;
}
Process* dequeue(Queue *q){

    Process *p = q->arr[q->front];
    q->front=(q->front+1) % MAX_SIZE;
    q->size--;
    return p;
}
int load_processes(const char *filename, Process processes[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open input file");
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%s %d %d", processes[count].pid, &processes[count].arrival_time, &processes[count].run_time) == 3) {
        processes[count].remaining_time = processes[count].run_time;
        processes[count].initial_schedule_time = -1; 
        processes[count].completion_time = -1; 
        count++;
    }

    fclose(file);
    return count;
}

void run_fcfs(int argc, char** argv){
   if(argc != 3){
        usage("Error: Invalid number of arguments");
    }
    Queue queue;
    initializeQueue(&queue);
    Process processes[MAX_SIZE];
    int num = load_processes(argv[2], processes);
    int enqueued[MAX_SIZE] = {0};
    int time = 0; 
    int finished = 0; 
    int context_switches = 0; 
    Process* current = NULL; 

    printf("Running FCFS\n");
    printf("Time | Running | Ready Queue\n");
    printf("-----------------------------\n");

    while(finished < num){
        
          for (int i = 0; i < num; i++) {
            if (processes[i].arrival_time <= time && processes[i].completion_time == -1 && enqueued[i] == 0) {
                enqueue(&queue, &processes[i]);
                enqueued[i] = 1;
            }
        }

        if (current == NULL && !isEmpty(&queue)) {
            current = dequeue(&queue);
            context_switches++;
            if (current->initial_schedule_time == -1) {
                current->initial_schedule_time = time; 
            }
        }

        printf("%3d - %d | %s   |", time, time + 1, current ? current->pid : "Idle");
        //Second loop for enqueue to print the processes that arrive at the end of the time unit
         for (int i = 0; i < num; i++) {
            if (processes[i].arrival_time <= time + 1 && processes[i].completion_time == -1 && enqueued[i] == 0) {
                enqueue(&queue, &processes[i]);
                enqueued[i] = 1;
            }
        }
        if(isEmpty(&queue)){
            printf("-\n");
        }
        else{
            for(int i = 0; i < queue.size; i++){
                int idx = (queue.front + i)  % MAX_SIZE;
                printf("%s ", queue.arr[idx]->pid);
            }
            printf("\n");
        }

        if (current) {
            current->remaining_time--;
            if (current->remaining_time == 0) {
                current->completion_time = time + 1; 
                finished++;
                current = NULL; 
            }
        }


       

        time++; 
    }
    double total_turnaround = 0;
    double total_response = 0;
    for(int i = 0; i < num; i++){
        total_response += (processes[i].initial_schedule_time - processes[i].arrival_time);
        total_turnaround += (processes[i].completion_time - processes[i].arrival_time);
    }
    printf("\nFCFS Execution Complete\n");
    printf("Average Response Time: %.2f ms\n", total_response / num);
    printf("Average Turnaround Time: %.2f ms\n", total_turnaround / num);
    printf("Total Context Switches: %d\n", context_switches-1);
}
    void run_rr(int argc, char** argv){

    }


