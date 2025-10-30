#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#define MAX_FRAMES 3  // Maximum number of frames in memory

typedef struct {
    int page_number;      // The page number stored in this frame
    int last_used_time;   // Timestamp or counter to implement LRU replacement
} PageFrame;

typedef struct {
    PageFrame frames[MAX_FRAMES];  // Array of page frames
    int num_frames;                // Number of frames currently in use
    int time_counter;              // Global counter to track usage time
    int page_faults;               // Count of page faults
    int total_requests;            // Total page requests made
} MemoryManager;

// Initialize the memory manager structure
void init_memory_manager(MemoryManager* mm);

// Request a page - load into memory if not present, count faults
void request_page(MemoryManager* mm, int page_number);

// Print statistics about memory usage and page faults
void print_statistics(MemoryManager* mm);

#endif // MEMORY_MANAGER_H
