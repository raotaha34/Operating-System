#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "security_module.h"

// Helper function to determine if a file is a system file
bool is_system_file(const char* filename) {
    // Mark files with "system" in the name as system files
    return strstr(filename, "system") != NULL;
}

// Permission matrix:
// Rows -> roles: 0 = Admin, 1 = Student, 2 = Guest
// Columns -> permissions: 0 = Read, 1 = Write, 2 = Delete
static int permission_matrix[3][3] = {
    {1, 1, 1},  // Admin: Full access
    {1, 1, 1},  // Student: Limited by file type (checked below)
    {1, 0, 0}   // Guest: Read-only
};

// Converts role enum to string
const char* role_to_string(UserRole role) {
    switch (role) {
        case ROLE_ADMIN: return "Admin";
        case ROLE_STUDENT: return "Student";
        case ROLE_GUEST: return "Guest";
        default: return "Unknown";
    }
}

// Converts permission enum to string
const char* permission_to_string(Permission permission) {
    switch (permission) {
        case PERMISSION_READ: return "read";
        case PERMISSION_WRITE: return "write";
        case PERMISSION_DELETE: return "delete";
        default: return "unknown";
    }
}

// Main permission check function
int has_permission(User user, Permission permission, const char* filename) {
    // Guest: only read allowed
    if (user.role == ROLE_GUEST && permission != PERMISSION_READ)
        return 0;

    // Student: can't delete system files
    if (user.role == ROLE_STUDENT &&
        permission == PERMISSION_DELETE &&
        is_system_file(filename))
        return 0;

    // Return based on matrix
    return permission_matrix[user.role][permission];
}

// Logs each access attempt to a file
void log_access_attempt(User user, Permission permission, const char* filename, int allowed) {
    FILE* log = fopen("security_log.txt", "a");
    if (!log) {
        printf("ERROR: Could not open log file.\n");
        return;
    }

    fprintf(log, "[SECURITY LOG] User %d (%s) tried to %s file '%s': %s\n",
            user.user_id,
            role_to_string(user.role),
            permission_to_string(permission),
            filename,
            allowed ? "ALLOWED" : "DENIED");

    fclose(log);
}
