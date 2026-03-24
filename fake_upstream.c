#include <arpa/inet.h>
#include <netinet/sctp.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_SCTP);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(2915);   // FE network-facing port
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(sock);
        return 1;
    }

    printf("Connected to FE upstream port 127.0.0.1:2915\n");

    unsigned char buf[8192];

    while (1) {
        int n = recv(sock, buf, sizeof(buf), 0);
        if (n <= 0) {
            perror("recv");
            break;
        }

        printf("Received %d bytes from FE (forwarded from TR):\n", n);
        for (int i = 0; i < n; i++) {
            printf("%02X ", buf[i]);
        }
        printf("\n");

        /*
         * For V1 testing:
         * echo the exact same payload back.
         * This is enough to prove FE can receive from upstream side.
         */
        if (send(sock, buf, n, 0) < 0) {
            perror("send");
            break;
        }

        printf("Echoed %d bytes back to FE\n", n);
    }

    close(sock);
    return 0;
}
