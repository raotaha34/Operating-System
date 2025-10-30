#include <stdio.h>
#include "memory_manager.h"

void init_memory_manager(MemoryManager* mm) {
    mm->num_frames = MAX_FRAMES;
    mm->time_counter = 0;
    mm->page_faults = 0;
    mm->total_requests = 0;

    for (int i = 0; i < MAX_FRAMES; i++) {
        mm->frames[i].page_number = -1;    // -1 means frame is empty
        mm->frames[i].last_used_time = 0;
    }
}

static int find_page(MemoryManager* mm, int page_number) {
    for (int i = 0; i < mm->num_frames; i++) {
        if (mm->frames[i].page_number == page_number) {
            return i;
        }
    }
    return -1;
}

static int find_lru(MemoryManager* mm) {
    int lru_index = 0;
    for (int i = 1; i < mm->num_frames; i++) {
        if (mm->frames[i].last_used_time < mm->frames[lru_index].last_used_time) {
            lru_index = i;
        }
    }
    return lru_index;
}

void request_page(MemoryManager* mm, int page_number) {
    mm->total_requests++;
    mm->time_counter++;

    int index = find_page(mm, page_number);
    if (index != -1) {
        // Page hit: update last used time
        mm->frames[index].last_used_time = mm->time_counter;
        printf("Page %d is already in memory.\n", page_number);
    } else {
        // Page fault: find empty frame or replace LRU
        mm->page_faults++;
        int loaded = 0;
        for (int i = 0; i < mm->num_frames; i++) {
            if (mm->frames[i].page_number == -1) {
                mm->frames[i].page_number = page_number;
                mm->frames[i].last_used_time = mm->time_counter;
                printf("Loaded page %d into free frame %d.\n", page_number, i);
                loaded = 1;
                break;
            }
        }
        if (!loaded) {
            int lru_index = find_lru(mm);
            printf("Page fault! Replacing page %d with page %d in frame %d.\n",
                   mm->frames[lru_index].page_number, page_number, lru_index);
            mm->frames[lru_index].page_number = page_number;
            mm->frames[lru_index].last_used_time = mm->time_counter;
        }
    }

    // Print current memory state
    printf("[Current Memory]: ");
    for (int i = 0; i < mm->num_frames; i++) {
        if (mm->frames[i].page_number != -1)
            printf("%d ", mm->frames[i].page_number);
        else
            printf("- ");
    }
    printf("\n");
}

void print_statistics(MemoryManager* mm) {
    printf("\n====== Memory Manager Stats ======\n");
    printf("Total Requests: %d\n", mm->total_requests);
    printf("Page Faults: %d\n", mm->page_faults);
    if (mm->total_requests > 0) {
        printf("Hit Rate: %.2f%%\n", ((mm->total_requests - mm->page_faults) / (float)mm->total_requests) * 100);
        printf("Page Fault Rate: %.2f%%\n", (mm->page_faults / (float)mm->total_requests) * 100);
    }
    printf("=================================\n");
}
