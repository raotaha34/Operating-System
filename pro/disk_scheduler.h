#ifndef DISK_SCHEDULER_H
#define DISK_SCHEDULER_H

#define MAX_DISK_REQUESTS 100

// Structure to hold a disk I/O request
typedef struct {
    int request_id;
    int page_number;     // The page that needs to be loaded
    int disk_block;      // Simulated disk block address
} DiskIORequest;

// Disk scheduler structure
typedef struct {
    DiskIORequest requests[MAX_DISK_REQUESTS];
    int request_count;
    int current_head_position;  // Current position of the disk head
    int total_seek_time;        // For performance analysis
    int total_requests_served;
} DiskScheduler;

// Functions
void init_disk_scheduler(DiskScheduler* scheduler, int start_head_pos);
void add_disk_request(DiskScheduler* scheduler, int request_id, int page_number, int disk_block);
void process_requests_sstf(DiskScheduler* scheduler);
void print_disk_stats(const DiskScheduler* scheduler);

#endif // DISK_SCHEDULER_H
