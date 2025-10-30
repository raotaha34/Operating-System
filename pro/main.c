#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "security_module.h"
#include "file_system.h"
#include "memory_manager.h"
#include "disk_scheduler.h"


// Global disk scheduler instance, memory manager instance
DiskScheduler disk_scheduler;
MemoryManager memory_manager;

typedef struct {
    int user_id;
    char password[50];
    UserRole role;
} Credential;

#define MAX_USERS 3

Credential users[MAX_USERS] = {
    {66329, "raotaha627", ROLE_ADMIN},
    {662484, "waliahmed", ROLE_ADMIN},
    {66666, "shahid", ROLE_STUDENT}
};

User current_user;

// Forward declarations
void log_memory_status();

int login(int id, const char* password, User* logged_in_user) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].user_id == id && strcmp(users[i].password, password) == 0) {
            logged_in_user->user_id = id;
            logged_in_user->role = users[i].role;
            return 1;
        }
    }
    return 0;
}

void manage_files() {
    int choice;
    char name[100], content[1024], buffer[1024];
    int perm;

    while (1) {
        printf("\n--- File Management Menu ---\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Back to Dashboard\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // flush newline

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", name);
                printf("Permission (0 = Read-Only, 1 = Read-Write): ");
                scanf("%d", &perm);
                create_file(name, perm == 0 ? FILE_READ_ONLY : FILE_READ_WRITE, current_user);
                break;
            case 2:
                printf("Enter file name: ");
                scanf("%s", name);
                getchar();
                printf("Enter content to write: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // remove newline
                write_file(name, content, current_user);
                break;
            case 3:
                printf("Enter file name to read: ");
                scanf("%s", name);
                if (read_file(name, buffer, current_user)) {
                    printf("[File Content]: %s\n", buffer);
                }
                break;
            case 4:
                printf("Enter file name to delete: ");
                scanf("%s", name);
                delete_file(name, current_user);
                break;
            case 5:
                list_files(current_user);
                break;
            case 6:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void admin_dashboard() {
    int choice;
    while (1) {
        printf("\n[LOGIN SUCCESS] Welcome Admin!\n");
        printf("======================================\n");
        printf("=========== SYSTEM MONITOR ===========\n");
        printf("======================================\n");

        printf("1. View Memory Log\n");
        printf("2. View Disk I/O Stats\n");
        printf("3. View Security Logs\n");
        printf("4. Manage Files\n");
        printf("5. Logout\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        getchar(); // flush newline

        switch (choice) {

            case 1: {
                 printf("\n[Memory Log] Do you want to simulate memory page requests? (y/n):");
                 char choice;
                 scanf(" %c", &choice);

                if (choice == 'y' || choice == 'Y') {
                // Example fixed sequence of page requests
                 int pages[] = {1, 2, 3, 1, 4,};
                int n = sizeof(pages) / sizeof(pages[0]);

                for (int i = 0; i < n; i++) {
                request_page(&memory_manager, pages[i]);
            }
       }
     
                print_statistics(&memory_manager);
                break;
}
            case 2: {
               printf("[Disk I/O] Simulate disk I/O requests? (y/n): ");
               char disk_choice;
               scanf(" %c", &disk_choice);

               if (disk_choice == 'y' || disk_choice == 'Y') {
               // Simulated disk requests (request_id, page_number, disk_block)
               add_disk_request(&disk_scheduler, 1, 1, 90);
               add_disk_request(&disk_scheduler, 2, 2, 40);
               add_disk_request(&disk_scheduler, 3, 3, 10);
               add_disk_request(&disk_scheduler, 4, 4, 60);
               add_disk_request(&disk_scheduler, 5, 5, 20);

               process_requests_sstf(&disk_scheduler);
                print_disk_stats(&disk_scheduler);
       } else {
                printf("No disk I/O simulation performed.\n");
     }

               break;
}

            case 3: {  // View Security Logs
              FILE* log = fopen("security_log.txt", "r");
             if (!log) {
             printf("No security log found.\n");
             break;
       }
             char line[256];
             printf("---- Security Log ----\n");
             while (fgets(line, sizeof(line), log)) {
             printf("%s", line);
     }
               fclose(log);
            break;
}

            case 4:
                manage_files();
                break;
            case 5:
                printf("Logging out Admin...\n\n");
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void student_dashboard() {
    int choice;
    while (1) {
        printf("\n[LOGIN SUCCESS] Welcome Student!\n");
        printf("1. View Your Files\n");
        printf("2. Create/Edit Your Files\n");
        printf("3. Read a File\n");
        printf("4. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        char name[100], content[1024], buffer[1024];
        switch (choice) {
            case 1:
                list_files(current_user);
                break;
            case 2:
                printf("Enter file name: ");
                scanf("%s", name);
                getchar();
                printf("Enter content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0;
                if (!create_file(name, FILE_READ_WRITE, current_user)) {
                    printf("Continuing to write existing file if it exists...\n");
                }
                write_file(name, content, current_user);
                break;
            case 3:
                printf("Enter file name to read: ");
                scanf("%s", name);
                if (read_file(name, buffer, current_user)) {
                    printf("[File Content]: %s\n", buffer);
                }
                break;
            case 4:
                printf("Logging out Student...\n\n");
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void guest_dashboard() {
    int choice;
    char name[100];
    char buffer[1024];

    while (1) {
        printf("\n[GUEST MODE] Limited Access\n");
        printf("1. List Available Files\n");
        printf("2. Read a File\n");
        printf("3. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                list_files(current_user);
                break;
            case 2:
                printf("Enter file name to read: ");
                scanf("%s", name);
                if (read_file(name, buffer, current_user)) {
                    printf("[File Content]: %s\n", buffer);
                }
                break;
            case 3:
                printf("Logging out Guest...\n\n");
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

// Function to print memory stats via memory_manager module
void log_memory_status() {
    print_statistics(&memory_manager);
}


int main() {
    init_file_system();
    init_memory_manager(&memory_manager);
    init_disk_scheduler(&disk_scheduler, 50); // Set disk head start position

    while (1) {
        int logged_in = 0;
        int attempts = 0;
        int id;
        char password[50];
        int role_choice = 0;
        printf("\n=====================================\n");
        printf("=====================================\n");
        printf("      Welcome to Mini OS Simulator   \n");
        printf("=====================================\n");
        printf("=====================================\n");
        printf("Login Options:\n");
        printf(" 1. Login as Admin\n");
        printf(" 2. Login as Your User\n");
        printf(" 3. Login as Guest\n");
        printf(" 4. Exit\n\n");

        while (role_choice < 1 || role_choice > 4) {
            printf("Select your login role (1-4): ");
            scanf("%d", &role_choice);
            if (role_choice < 1 || role_choice > 4) {
                printf("Invalid choice. Please choose between 1 and 4.\n");
            }
        }

        if (role_choice == 4) {
            printf("Exiting program. Goodbye!\n");
            break;
        }

        UserRole expected_role = ROLE_GUEST;
        if (role_choice == 1) expected_role = ROLE_ADMIN;
        else if (role_choice == 2) expected_role = ROLE_STUDENT;
        else if (role_choice == 3) expected_role = ROLE_GUEST;

        if (expected_role == ROLE_GUEST) {
            current_user.user_id = 0;
            current_user.role = ROLE_GUEST;
            logged_in = 1;
            printf("Logged in as Guest. Welcome to Mini OS Simulator!\n\n");
        } else {
            attempts = 0;
            while (attempts < 3 && !logged_in) {
                printf("\nLogin Attempt %d of 3\n", attempts + 1);
                printf("Enter User ID (or enter 0 to go back): ");
                scanf("%d", &id);
                if (id == 0) {
                    printf("Going back to role selection...\n\n");
                    break;
                }
                printf("Enter Password: ");
                scanf("%s", password);

                if (login(id, password, &current_user)) {
                    if (current_user.role == expected_role) {
                        logged_in = 1;
                        break;
                    } else {
                        printf("Role mismatch: You selected '%s' but credentials are for '%s'.\n\n",
                               role_to_string(expected_role), role_to_string(current_user.role));
                        attempts++;
                    }
                } else {
                    printf("Invalid ID or password.\n\n");
                    attempts++;
                }
            }

            if (attempts >= 3) {
                printf("Maximum login attempts exceeded. Returning to role selection...\n\n");
            }
        }

        if (logged_in) {
            if (current_user.role == ROLE_ADMIN) {
                admin_dashboard();
            } else if (current_user.role == ROLE_STUDENT) {
                student_dashboard();
            } else if (current_user.role == ROLE_GUEST) {
                guest_dashboard();
            }
        }
    }

    return 0;
}
