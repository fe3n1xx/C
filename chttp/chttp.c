#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "chttp.h"

void serve_file(int client_fd, const char *filepath, const char *content_type) {
    // Open file in read
    FILE *file = fopen(filepath, "rb");
    if (file == NULL) {
        const char *response =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/html\r\n"
            "\r\n"
            "<h1>404 - Page not found</h1><br>"
            "<p>Try one of these pages:</p><br>"
            "<p>http://localhost:8080/</p><br>"
            "<p>http://localhost:8080/about</p><br>";
        write(client_fd, response, strlen(response));
        return;
    }
    // Get *file filesize
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    
    char header[512];
    int header_len = snprintf(header, sizeof(header),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %ld\r\n"
        "Cache-Control: no-store\r\n"
        "\r\n",
        content_type, file_size
    );
}

void handle_client(int client_fd) {
    // read request
    char buffer[4096] = {0};
    read(client_fd, buffer, sizeof(buffer) - 1);

    //char method[16 = [0]] oops
    char method[16] = {0};
    char path[256] = {0};
    sscanf(buffer, "%15s %255s", method, path);

    // respond to request w/ serve_file
    serve_file(client_fd, path, "HTTP/1.1");

    close(client_fd);
}