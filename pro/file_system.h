#ifndef FILE_SYSTEM_H
#define FILE_SYSTEM_H

#include "security_module.h"

#define MAX_FILES 100
#define MAX_FILE_NAME 100
#define MAX_CONTENT_SIZE 1024

typedef enum {
    FILE_READ_ONLY,
    FILE_READ_WRITE
} FilePermission;

typedef struct {
    char name[MAX_FILE_NAME];
    FilePermission permission;
    User owner;
    char content[MAX_CONTENT_SIZE];
    int in_use;
} File;

void init_file_system();
int create_file(const char* name, FilePermission permission, User user);
int write_file(const char* name, const char* content, User user);
int read_file(const char* name, char* buffer, User user);
int delete_file(const char* name, User user);
void list_files(User user);

#endif
