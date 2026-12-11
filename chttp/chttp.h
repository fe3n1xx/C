#ifndef CHTTP_H
#define CHTTP_H

void handle_client(int client_fd);
void serve_file(int client_fd, const char *filepath, const char *content_type);
const char *get_mime_type(const char *filepath);

#endif