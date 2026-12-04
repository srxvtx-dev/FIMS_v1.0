#include <stdio.h>
#include <string.h>

unsigned long get_hash(char *path)
{
    FILE *fp = fopen(path, "rb");
    unsigned long hash = 5381;
    int c;

    if (fp == NULL)
        return 0;

    while ((c = fgetc(fp)) != EOF)
        hash = hash * 33 + c;

    fclose(fp);
    return hash;
}

void register_file(void)
{
    char path[300];
    FILE *db;

    printf("Enter file path: ");
    fgets(path, sizeof(path), stdin);
    path[strcspn(path, "\r\n")] = '\0';

    if (get_hash(path) == 0)
    {
        printf("File not found.\n");
        return;
    }

    db = fopen("fims_db.txt", "a");
    fprintf(db, "%lu %s\n", get_hash(path), path);
    fclose(db);

    printf("File registered. Hash: %lu\n", get_hash(path));
}

void check_files(void)
{
    FILE *db = fopen("fims_db.txt", "r");
    char path[300];
    unsigned long saved;
    int total = 0, failed = 0;

    if (db == NULL)
    {
        printf("No files registered yet.\n");
        return;
    }

    printf("\n===== SECURITY REPORT =====\n");

    while (fscanf(db, "%lu %299[^\n]", &saved, path) == 2)
    {
        total++;
        printf("\nFile   : %s\n", path);

        if (get_hash(path) == saved)
        {
            printf("Status : OK - File is fine.\n");
        }
        else
        {
            printf("Status : FAILED - File integrity compromised!\n");
            failed++;
        }
    }

    fclose(db);

    printf("\nTotal files: %d | Safe: %d | Modified: %d\n", total, total - failed, failed);
}

int main(void)
{
    int choice = 0;
    char input[10];

    printf("===== FIMS - FILE INTEGRITY MONITOR =====\n");
    printf("\n1. Register a file\n");
    printf("2. Check file integrity\n");
    printf("3. Exit\n");

    while (choice != 3)
    {
        printf("\nEnter choice (1/2/3): ");

        fgets(input, sizeof(input), stdin);
        sscanf(input, "%d", &choice);

        if (choice == 1)
            register_file();
        else if (choice == 2)
            check_files();
    }

    return 0;
}