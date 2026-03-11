#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASEDIR "notes/"
#define ADMIN_PASSWORD "admin123"

void print_usage(const char *prog) {
    printf("Usage:\n");
    printf("  %s read <filename>\n", prog);
    printf("  %s greet <name>\n", prog);
    printf("  %s backup <target>\n", prog);
    printf("  %s login <password>\n", prog);
    printf("  %s log <message>\n", prog);
}

void read_note(const char *filename) {
    char path[64];
    FILE *f;
    char buffer[128];

    strcpy(path, BASEDIR);
    strcat(path, filename);

    f = fopen(path, "r");
    if (f == NULL) {
        printf("Could not open file: %s\n", path);
        return;
    }

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        printf("%s", buffer);
    }

    fclose(f);
}

void greet_user(const char *name) {
    char buf[32];

    strcpy(buf, name);

    printf("Hello, %s\n", buf);
}

void backup_notes(const char *target) {
    char cmd[128];

    sprintf(cmd, "tar -czf backup.tar.gz %s", target);
    system(cmd);

    printf("Backup completed.\n");
}

void login(const char *password) {
    if (strcmp(password, ADMIN_PASSWORD) == 0) {
        printf("Admin login successful.\n");
    } else {
        printf("Login failed.\n");
    }
}

void write_log(const char *message) {
    FILE *log = fopen("app.log", "a");
    if (!log) {
        printf("Could not open log file.\n");
        return;
    }

    fprintf(log, message);
    fprintf(log, "\n");
    fclose(log);

    printf("Message logged.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "read") == 0) {
        read_note(argv[2]);
    } else if (strcmp(argv[1], "greet") == 0) {
        greet_user(argv[2]);
    } else if (strcmp(argv[1], "backup") == 0) {
        backup_notes(argv[2]);
    } else if (strcmp(argv[1], "login") == 0) {
        login(argv[2]);
    } else if (strcmp(argv[1], "log") == 0) {
        write_log(argv[2]);
    } else {
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}
