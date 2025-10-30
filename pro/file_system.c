#ifdef _WIN32
    #include <direct.h>  // for _mkdir on Windows
#else
    #include <sys/stat.h> // for mkdir on Unix/Linux
#endif

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "file_system.h"
#include "security_module.h"

static File files[MAX_FILES];

// Helper: get folder path by user role
const char* get_folder_by_role(UserRole role) {
    switch (role) {
        case ROLE_ADMIN: return "admin_files/";
        case ROLE_STUDENT: return "student_files/";
        default: return "guest_files/";
    }
}

// Ensure folder exists
void ensure_folder_exists(const char* folder) {
#ifdef _WIN32
    _mkdir(folder);
#else
    mkdir(folder, 0755);
#endif
}

// Initialize file system
void init_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        files[i].in_use = 0;
    }
}

// Create a file
int create_file(const char* name, FilePermission permission, User user) {
    const char* folder = get_folder_by_role(user.role);
    ensure_folder_exists(folder);

    char filepath[256];
    snprintf(filepath, sizeof(filepath), "%s%s", folder, name);

    int allowed = has_permission(user, PERMISSION_WRITE, name);
    log_access_attempt(user, PERMISSION_WRITE, name, allowed);

    if (!allowed) {
        printf("Permission denied to create file '%s'.\n", name);
        return 0;
    }

    FILE* f = fopen(filepath, "w");
    if (!f) {
        printf("Failed to create file '%s'.\n", filepath);
        return 0;
    }
    fclose(f);

    for (int i = 0; i < MAX_FILES; i++) {
        if (!files[i].in_use) {
            strcpy(files[i].name, name);
            files[i].permission = permission;
            files[i].owner = user;
            files[i].in_use = 1;
            files[i].content[0] = '\0';
            printf("File '%s' created successfully at '%s'.\n", name, filepath);
            return 1;
        }
    }
    printf("File creation failed. Storage full.\n");
    return 0;
}

// Write to file
int write_file(const char* name, const char* content, User user) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].in_use && strcmp(files[i].name, name) == 0) {
            int allowed = has_permission(user, PERMISSION_WRITE, files[i].name);
            log_access_attempt(user, PERMISSION_WRITE, files[i].name, allowed);

            if (allowed && files[i].permission == FILE_READ_WRITE &&
                (user.user_id == files[i].owner.user_id || user.role == ROLE_ADMIN)) {

                const char* folder = get_folder_by_role(files[i].owner.role);
                char filepath[256];
                snprintf(filepath, sizeof(filepath), "%s%s", folder, name);

                FILE* f = fopen(filepath, "w");
                if (!f) {
                    printf("Failed to write to file '%s'.\n", filepath);
                    return 0;
                }
                fputs(content, f);
                fclose(f);

                strncpy(files[i].content, content, sizeof(files[i].content) - 1);
                files[i].content[sizeof(files[i].content) - 1] = '\0';

                printf("File '%s' written successfully.\n", name);
                return 1;
            } else {
                printf("Permission denied for writing file '%s'.\n", name);
                return 0;
            }
        }
    }
    printf("File '%s' not found.\n", name);
    return 0;
}

// Read from file
int read_file(const char* name, char* buffer, User user) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].in_use && strcmp(files[i].name, name) == 0) {
            int allowed = has_permission(user, PERMISSION_READ, files[i].name);
            log_access_attempt(user, PERMISSION_READ, files[i].name, allowed);

            if (allowed) {
                const char* folder = get_folder_by_role(files[i].owner.role);
                char filepath[256];
                snprintf(filepath, sizeof(filepath), "%s%s", folder, name);

                FILE* f = fopen(filepath, "r");
                if (!f) {
                    printf("Failed to read file '%s'.\n", filepath);
                    return 0;
                }

                size_t len = fread(buffer, 1, MAX_CONTENT_SIZE - 1, f);
                buffer[len] = '\0';
                fclose(f);

                printf("Reading file '%s':\n%s\n", name, buffer);
                return 1;
            } else {
                printf("Permission denied for reading file '%s'.\n", name);
                return 0;
            }
        }
    }
    printf("File '%s' not found.\n", name);
    return 0;
}

// Delete file
int delete_file(const char* name, User user) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].in_use && strcmp(files[i].name, name) == 0) {
            int allowed = has_permission(user, PERMISSION_DELETE, files[i].name);
            log_access_attempt(user, PERMISSION_DELETE, files[i].name, allowed);

            if (allowed && (user.user_id == files[i].owner.user_id || user.role == ROLE_ADMIN)) {
                const char* folder = get_folder_by_role(files[i].owner.role);
                char filepath[256];
                snprintf(filepath, sizeof(filepath), "%s%s", folder, name);

                if (remove(filepath) == 0) {
                    printf("File '%s' deleted from disk.\n", filepath);
                } else {
                    printf("Failed to delete file '%s' from disk.\n", filepath);
                    return 0;
                }

                files[i].in_use = 0;
                printf("File '%s' deleted successfully.\n", name);
                return 1;
            } else {
                printf("Permission denied to delete file '%s'.\n", name);
                return 0;
            }
        }
    }
    printf("File '%s' not found.\n", name);
    return 0;
}

// List files visible to user
void list_files(User user) {
    printf("Files visible to user %d (%s):\n", user.user_id, role_to_string(user.role));
    int found = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (files[i].in_use) {
            if (has_permission(user, PERMISSION_READ, files[i].name)) {
                printf("- %s (%s)\n", files[i].name,
                       files[i].permission == FILE_READ_ONLY ? "READ_ONLY" : "READ_WRITE");
                found = 1;
            }
        }
    }
    if (!found) {
        printf("No files found.\n");
    }
}
