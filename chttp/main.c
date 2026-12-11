#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "chttp.h"

// threader
void *client_thread(void *arg) {
    int client_fd = *(int *)arg;
    free(arg);
    handle_client(client_fd);
    return NULL;
}
// Int main
int main() {
    // Create server socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    // Socket address
    struct sockaddr_in addr = {0};
    // IPV4
    addr.sin_family = AF_INET;
    // Listen on localhost or any netwk interface
    addr.sin_addr.s_addr = INADDR_ANY;
    // converts 8080 to network byte order
    addr.sin_port = htons(8080);

    // Prevent addr already in use
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Bind the server
    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));

    // Start listening (allow up to 10 queued connections)
    listen(server_fd, 10);

    // Running loop
    while (1) {
        // Wait for a client - pauses untill visit localhost:8080 (or the server address)
        int client_fd = accept(server_fd, NULL, NULL);
        // avoid server hiccups
        if (client_fd < 0) continue;

        int *client_ptr = malloc(sizeof(int));
        if (client_ptr == NULL) { close(client_fd); continue; }
        *client_ptr = client_fd;

        // multithreader
        pthread_t tid;
        if (pthread_create(&tid, NULL, client_thread, client_ptr) != 0) {
            perror("pthread_create");
            free(client_ptr);
            close(client_fd);
        } else {
            pthread_detach(tid);
        }
    }
}