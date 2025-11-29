#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 3000
#define MAX 1024

int main() {
    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("0. Exit\n");
        printf("Your choice: ");

        int choice;
        scanf("%d", &choice);
        getchar();

        if (choice == 0) break;

        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in servaddr;

        servaddr.sin_family = AF_INET;
        servaddr.sin_port = htons(PORT);
        servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

        connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

        char message[MAX];
        char username[100], email[100], password[100], recvbuf[MAX];

        if (choice == 1) {
            printf("Nhập username: "); scanf("%s", username);
            printf("Nhập email: ");    scanf("%s", email);
            printf("Nhập password: "); scanf("%s", password);

            sprintf(message, "register %s %s %s", username, email, password);
        }

        else if (choice == 2) {
            printf("Nhập username: "); scanf("%s", username);
            printf("Nhập password: "); scanf("%s", password);

            sprintf(message, "login %s %s", username, password);
        }

        send(sockfd, message, strlen(message), 0);

        int n = recv(sockfd, recvbuf, MAX, 0);
        recvbuf[n] = '\0';

        printf("SERVER: %s\n", recvbuf);

        if (choice == 2 && strcmp(recvbuf, "login success") == 0) {
            printf("\n===== LOGIN SUCCESS =====\n");
            printf("1. Search Flight\n");
            printf("2. Booking\n");
            printf("3. Cancel Ticket\n");
            printf("… (demo)\n");
        }

        close(sockfd);
    }

    return 0;
}
