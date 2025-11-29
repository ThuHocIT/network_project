#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 3000
#define MAX 1024
#define DB_FILE "database.txt"

// Kiểm tra user đã tồn tại
int check_user_exists(char *username) {
    FILE *f = fopen(DB_FILE, "r");
    if (!f) return 0;

    char u[100], e[100], p[100];
    while (fscanf(f, "%s %s %s", u, e, p) != EOF) {
        if (strcmp(u, username) == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

// Đăng ký user mới
int register_user(char *username, char *email, char *password) {
    if (check_user_exists(username)) return 0;

    FILE *f = fopen(DB_FILE, "a");
    if (!f) return 0;

    fprintf(f, "%s %s %s\n", username, email, password);
    fclose(f);
    return 1;
}

// Kiểm tra login
int login_user(char *username, char *password) {
    FILE *f = fopen(DB_FILE, "r");
    if (!f) return 0;

    char u[100], e[100], p[100];
    while (fscanf(f, "%s %s %s", u, e, p) != EOF) {
        if (strcmp(u, username) == 0 && strcmp(p, password) == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    listen(listenfd, 5);

    printf("SERVER đang chạy…\n");

    while (1) {
        len = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &len);

        printf("Client kết nối.\n");

        char buffer[MAX];
        int n = recv(connfd, buffer, MAX, 0);
        buffer[n] = '\0';

        printf("MESSAGE từ client: %s\n", buffer);

        char command[20], username[100], email[100], password[100];

        // Xử lý REGISTER
        if (sscanf(buffer, "register %s %s %s", username, email, password) == 3) {
            if (register_user(username, email, password))
                send(connfd, "register success", 17, 0);
            else
                send(connfd, "register fail", 14, 0);
        }

        // Xử lý LOGIN
        else if (sscanf(buffer, "login %s %s", username, password) == 2) {
            if (login_user(username, password))
                send(connfd, "login success", 13, 0);
            else
                send(connfd, "login fail", 11, 0);
        }

        close(connfd);
    }

    return 0;
}
