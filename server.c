#include <sys/socket.h>
#include <string.h>
#include <fcntl.h>
#include <sys/sendfile.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
#include <netinet/in.h>

void main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {
        AF_INET,
        htons(8080),  //converts port to hex value
        0
    };
    bind(s, (struct sockaddr *)&addr, sizeof(addr));
    listen(s, 10);
    int client_fd = accept(s, 0, 0);
    char buffer[256] = {0};
    recv(client_fd, buffer, 255, 0); 
    // GET /file.html .....
    char *f = buffer + 5;
    *strchr(f, ' ') = 0;

    struct stat st;
    int opened_fd = open(f, O_RDONLY);
    fstat(opened_fd, &st); 

    char header[64];
    int hlen = snprintf(header, sizeof(header), "HTTP/1.1 200 OK\r\nContent-Length: %ld\r\n\r\n", st.st_size);
    write(client_fd, header, hlen); 

    sendfile(client_fd, opened_fd, 0, st.st_size); 
    close(opened_fd);
    close(client_fd);
    close(s);
}
