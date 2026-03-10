#include "fcfs.h"

void fcfs_scheduling(SchedulerContext *ctx)
{
    
    reset_process_states(ctx);

    
    Process local_processes[MAX_PROCESSES];
    for (int i = 0; i < ctx->num_processes; i++)
    {
        local_processes[i] = ctx->processes[i];
    }

    
    for (int i = 0; i < ctx->num_processes - 1; i++)
    {
        for (int j = 0; j < ctx->num_processes - 1 - i; j++)
        {
            int swap = 0;

            if (local_processes[j].arrival_time > local_processes[j + 1].arrival_time)
            {
                swap = 1;
            }
            else if (local_processes[j].arrival_time == local_processes[j + 1].arrival_time &&
                     local_processes[j].pid > local_processes[j + 1].pid)
            {
                swap = 1;
            }

            if (swap)
            {
                Process temp = local_processes[j];
                local_processes[j] = local_processes[j + 1];
                local_processes[j + 1] = temp;
            }
        }
    }

    
    int current_time = 0;

    for (int i = 0; i < ctx->num_processes; i++)
    {
        
        if (current_time < local_processes[i].arrival_time)
        {
            current_time = local_processes[i].arrival_time;
        }

        
        int completion_time = current_time + local_processes[i].burst_time;

        
        for (int j = 0; j < ctx->num_processes; j++)
        {
            if (ctx->processes[j].pid == local_processes[i].pid)
            {
                ctx->processes[j].completion_time = completion_time;
                break;
            }
        }

        
        current_time = completion_time;
    }

    
    display_results(ctx, "First-Come-First-Served (FCFS):");
}