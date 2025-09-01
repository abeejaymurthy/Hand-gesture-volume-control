#include <stdio.h>

#include <stdlib.h>



#define MAX_TIME 10 // Maximum simulation time



// Task Structure

typedef struct {

    int id;             // Task ID

    int period;         // Period of the task

    int execution_time; // Execution time of the task

    int remaining_time; // Remaining time of the task

    int deadline;       // Deadline of the task

    int priority;       // Priority of the task (for RM)

} Task;



// Function to sort tasks based on their period (for RM scheduling)

void sort_by_period(Task tasks[], int num_tasks) {

    for (int i = 0; i < num_tasks - 1; i++) {

        for (int j = i + 1; j < num_tasks; j++) {

            if (tasks[i].period > tasks[j].period) {

                // Swap tasks[i] and tasks[j]

                Task temp = tasks[i];

                tasks[i] = tasks[j];

                tasks[j] = temp;

            }

        }

    }

}



// Function to sort tasks based on their deadline (for EDF scheduling)

void sort_by_deadline(Task tasks[], int num_tasks, int current_time) {

    for (int i = 0; i < num_tasks; i++) {

        tasks[i].deadline = current_time + tasks[i].period;

    }



    for (int i = 0; i < num_tasks - 1; i++) {

        for (int j = i + 1; j < num_tasks; j++) {

            if (tasks[i].deadline > tasks[j].deadline) {

                // Swap tasks[i] and tasks[j]

                Task temp = tasks[i];

                tasks[i] = tasks[j];

                tasks[j] = temp;

            }

        }

    }

}



// RM Scheduling Algorithm

void rate_monotonic_schedule(Task tasks[], int num_tasks) {

    int time = 0;



    // Initialize remaining time for each task

    for (int i = 0; i < num_tasks; i++) {

        tasks[i].remaining_time = tasks[i].execution_time;

    }



    while (time < MAX_TIME) {

        // Check if task periods have expired and reset remaining time

        for (int i = 0; i < num_tasks; i++) {

            if (time % tasks[i].period == 0) {

                tasks[i].remaining_time = tasks[i].execution_time;

            }

        }



        // Find the highest priority task (RM: shortest period)

        Task* selected_task = NULL;

        for (int i = 0; i < num_tasks; i++) {

            if (tasks[i].remaining_time > 0 && (selected_task == NULL || tasks[i].period < selected_task->period)) {

                selected_task = &tasks[i];

            }

        }



        // Run the selected task for 1 time unit

        if (selected_task != NULL) {

            selected_task->remaining_time--;

            printf("Time %d: Task %d is running (RM)\n", time, selected_task->id);

        }



        time++;

    }

}



// EDF Scheduling Algorithm

void earliest_deadline_first_schedule(Task tasks[], int num_tasks) {

    int time = 0;



    // Initialize remaining time for each task

    for (int i = 0; i < num_tasks; i++) {

        tasks[i].remaining_time = tasks[i].execution_time;

    }



    while (time < MAX_TIME) {

        // Sort tasks by deadline

        sort_by_deadline(tasks, num_tasks, time);



        // Run the task with the earliest deadline

        Task* selected_task = NULL;

        for (int i = 0; i < num_tasks; i++) {

            if (tasks[i].remaining_time > 0) {

                selected_task = &tasks[i];

                break;

            }

        }



        // Run the selected task for 1 time unit

        if (selected_task != NULL) {

            selected_task->remaining_time--;

            printf("Time %d: Task %d is running (EDF)\n", time, selected_task->id);

        }



        // Reset the task period after execution time is over

        for (int i = 0; i < num_tasks; i++) {

            if (time % tasks[i].period == 0) {

                tasks[i].remaining_time = tasks[i].execution_time;

            }

        }



        time++;

    }

}



int main() {

    int num_tasks;

    printf("Enter the number of tasks: ");

    scanf("%d", &num_tasks);



    // Declare an array of tasks based on the user's input

    Task tasks[num_tasks];



    // Input task details from the user

    for (int i = 0; i < num_tasks; i++) {

        printf("\nEnter details for Task %d:\n", i + 1);

        tasks[i].id = i + 1;  // Task ID

        printf("Enter the period for Task %d: ", tasks[i].id);

        scanf("%d", &tasks[i].period);

        printf("Enter the execution time for Task %d: ", tasks[i].id);

        scanf("%d", &tasks[i].execution_time);

    }



    // Ask the user which scheduling algorithm to use

    int choice;

    printf("\nChoose the scheduling algorithm:\n");

    printf("1. Rate Monotonic (RM)\n");

    printf("2. Earliest Deadline First (EDF)\n");

    printf("Enter your choice: ");

    scanf("%d", &choice);



    // Run the selected scheduling algorithm

    if (choice == 1) {

        // Sort tasks by period for RM

        sort_by_period(tasks, num_tasks);

        printf("\nRunning Rate Monotonic Scheduling...\n");

        rate_monotonic_schedule(tasks, num_tasks);

    } else if (choice == 2) {

        printf("\nRunning Earliest Deadline First Scheduling...\n");

        earliest_deadline_first_schedule(tasks, num_tasks);

    } else {

        printf("Invalid choice!\n");

    }



    return 0;

}