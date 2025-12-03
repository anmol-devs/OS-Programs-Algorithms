#include<stdio.h>

int main(){
    int n, i;
    int waiting_time[20], burst_time[20], turnaround_time[20];
    float avg_waiting_time = 0, avg_turnaround_time = 0;

    print("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter the burst time for each process:\n");
    for (i = 0; i < n; i++){
        printf("Process %d: ", i+1);
        scanf("%d", &burst_time[i]);
    }

    waiting_time[0] = 0;
    for(i = 1; i < n; i++){
        waiting_time[i] = waiting_time[i-1] + burst_time[i-1];
    }

    for(i = 0; i < n; i++){
        turnaround_time[i] = burst_time[i] + waiting_time[i];

        avg_turnaround_time += turnaround_time[i];
        avg_waiting_time += waiting_time[i];
    }

    avg_turnaround_time /= n;
    avg_waiting_time /= n;

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for(i = 0; i < n; i++){
        printf("P%d\t\t%d\t\t%d\t\t%d\n", i + 1, burst_time[i], waiting_time[i], turnaround_time[i]);
    }

    printf("\nAverage waiting time: %.2f", avg_waiting_time);
    printf("\nAverage turnarounf time: %.2f", avg_turnaround_time);

    return 0;

}