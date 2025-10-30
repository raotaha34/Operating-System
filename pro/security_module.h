#ifndef SECURITY_MODULE_H
#define SECURITY_MODULE_H

// Define user roles
typedef enum {
    ROLE_ADMIN,
    ROLE_STUDENT,
    ROLE_GUEST
} UserRole;

// User structure
typedef struct {
    int user_id;
    UserRole role;
} User;

// Define permission types
typedef enum {
    PERMISSION_READ,
    PERMISSION_WRITE,
    PERMISSION_DELETE
} Permission;

// Check if user has permission to perform an action on a file
int has_permission(User user, Permission permission, const char* filename);

// Logging function to track access attempts (allowed or denied)
void log_access_attempt(User user, Permission permission, const char* filename, int allowed);

// Converts a role enum to a string for display/logging
const char* role_to_string(UserRole role);

// Converts a permission enum to a string for display/logging
const char* permission_to_string(Permission permission);

#endif  // SECURITY_MODULE_H
