#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "disk_scheduler.h"

// Initialize the disk scheduler
void init_disk_scheduler(DiskScheduler* scheduler, int start_head_pos) {
    scheduler->request_count = 0;
    scheduler->current_head_position = start_head_pos;
    scheduler->total_seek_time = 0;
    scheduler->total_requests_served = 0;
}

// Add a new disk I/O request
void add_disk_request(DiskScheduler* scheduler, int request_id, int page_number, int disk_block) {
    if (scheduler->request_count >= MAX_DISK_REQUESTS) {
        printf("Error: Disk I/O request queue is full.\n");
        return;
    }

    DiskIORequest req;
    req.request_id = request_id;
    req.page_number = page_number;
    req.disk_block = disk_block;

    scheduler->requests[scheduler->request_count++] = req;
}

// Helper function to find the index of the closest request (SSTF)
int find_closest_request(DiskScheduler* scheduler, int head_pos, int* served_flags) {
    int min_distance = INT_MAX;
    int closest_index = -1;

    for (int i = 0; i < scheduler->request_count; i++) {
        if (!served_flags[i]) {
            int distance = abs(scheduler->requests[i].disk_block - head_pos);
            if (distance < min_distance) {
                min_distance = distance;
                closest_index = i;
            }
        }
    }

    return closest_index;
}

// Process requests using Shortest Seek Time First (SSTF)
void process_requests_sstf(DiskScheduler* scheduler) {
    if (scheduler->request_count == 0) {
        printf("No disk I/O requests to process.\n");
        return;
    }

    int served_flags[MAX_DISK_REQUESTS] = {0};

    while (scheduler->total_requests_served < scheduler->request_count) {
        int index = find_closest_request(scheduler, scheduler->current_head_position, served_flags);
        if (index == -1) break;

        DiskIORequest* req = &scheduler->requests[index];

        int seek_time = abs(req->disk_block - scheduler->current_head_position);
        scheduler->total_seek_time += seek_time;

        printf("[Disk I/O] Serving Request ID: %d, Page: %d, Block: %d (Seek: %d)\n",
               req->request_id, req->page_number, req->disk_block, seek_time);

        scheduler->current_head_position = req->disk_block;
        served_flags[index] = 1;
        scheduler->total_requests_served++;
    }
}

// Print disk scheduling statistics
void print_disk_stats(const DiskScheduler* scheduler) {
    printf("====== Disk Scheduler Stats ======\n");
    printf("Total Requests Served: %d\n", scheduler->total_requests_served);
    printf("Total Seek Time: %d\n", scheduler->total_seek_time);
    if (scheduler->total_requests_served > 0) {
        printf("Average Seek Time: %.2f\n",
               (float)scheduler->total_seek_time / scheduler->total_requests_served);
    }
    printf("==================================\n");
}
