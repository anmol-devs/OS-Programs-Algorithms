#include <stdio.h>

int main() {
    int n, i, time = 0, completed = 0;
    int arrival[20], burst[20], priority[20];
    int rem[20]; // remaining burst times
    int completion[20], turnaround[20], waiting[20];
    int is_completed[20];

    // For a simple Gantt chart
    int gantt_proc[1000], gantt_time[1000], gidx = 0;

    printf("Enter number of processes (max 20): ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Process %d arrival time: ", i + 1);
        scanf("%d", &arrival[i]);
        printf("Process %d burst time: ", i + 1);
        scanf("%d", &burst[i]);
        printf("Process %d priority (smaller = higher priority): ", i + 1);
        scanf("%d", &priority[i]);

        rem[i] = burst[i];       // initialize remaining time
        is_completed[i] = 0;     // not completed initially
    }

    // If there are processes with arrival > 0, set time to earliest arrival
    int earliest = arrival[0];
    for (i = 1; i < n; i++) if (arrival[i] < earliest) earliest = arrival[i];
    time = earliest;

    while (completed < n) {
        // Find process with highest priority among arrived & not completed
        int idx = -1;
        int highest_priority = 1e9; // large number
        for (i = 0; i < n; i++) {
            if (!is_completed[i] && arrival[i] <= time && rem[i] > 0) {
                if (priority[i] < highest_priority) {
                    highest_priority = priority[i];
                    idx = i;
                } else if (priority[i] == highest_priority) {
                    // Tie breaker: choose the one with earlier arrival, then lower index
                    if (arrival[i] < arrival[idx]) idx = i;
                }
            }
        }

        if (idx != -1) {
            // Execute this process for 1 time unit (preemptive simulation)
            rem[idx]--;
            // record for gantt chart
            if (gidx == 0 || gantt_proc[gidx - 1] != idx) {
                gantt_proc[gidx] = idx;
                gantt_time[gidx] = time; // start time of this slot
                gidx++;
            }

            time++; // time moves forward by 1
            if (rem[idx] == 0) {
                // process finished
                completion[idx] = time;
                turnaround[idx] = completion[idx] - arrival[idx];
                waiting[idx] = turnaround[idx] - burst[idx];
                is_completed[idx] = 1;
                completed++;
            }
        } else {
            // No process has arrived yet or all arrived ones are completed -> idle time
            time++;
        }
    }

    // Print results
    printf("\nProcess\tArrival\tBurst\tPriority\tCompletion\tTurnaround\tWaiting\n");
    float total_tat = 0, total_wt = 0;
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\t\t%d\n",
               i + 1, arrival[i], burst[i], priority[i],
               completion[i], turnaround[i], waiting[i]);
        total_tat += turnaround[i];
        total_wt += waiting[i];
    }

    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
    printf("Average Waiting Time    = %.2f\n", total_wt / n);

    // Print a simple Gantt chart
    printf("\nGantt Chart (Process numbers and start times):\n");
    for (i = 0; i < gidx; i++) {
        printf("| P%d (start %d) ", gantt_proc[i] + 1, gantt_time[i]);
    }
    printf("|\n");
    // Also print completion times timeline
    printf("Timeline: ");
    for (i = 0; i < gidx; i++) {
        printf("%d -> ", gantt_time[i]);
    }
    printf("%d\n", time); // final time

    return 0;
}