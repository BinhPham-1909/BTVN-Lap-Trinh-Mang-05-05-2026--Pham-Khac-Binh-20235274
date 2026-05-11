#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/wait.h> 

#define PORT 8080
#define NUM_WORKERS 4

int main() {
    
    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listener == -1) return 1;

    int opt = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);

    if (bind(listener, (struct sockaddr *)&addr, sizeof(addr)) < 0) return 1;
    if (listen(listener, 10) < 0) return 1;

    printf("Preforking HTTP Server dang lang nghe o cong %d...\n", PORT);
    printf("Da khoi tao %d tien trinh con san sang phuc vu.\n\n", NUM_WORKERS);

    
    for (int i = 0; i < NUM_WORKERS; i++) {
        pid_t pid = fork();
        
        if (pid == 0) {
            
            printf("[Worker %d] PID %d da san sang.\n", i + 1, getpid());
            
            
            while (1) {
                int client = accept(listener, NULL, NULL);
                if (client == -1) continue;

                printf("[PID: %d] New client connected: %d\n", getpid(), client);
                
               
                char buf[1024];
                int ret = recv(client, buf, sizeof(buf) - 1, 0); 
                
                if (ret > 0) {
                    buf[ret] = 0;
                    puts(buf); 
                   
                    char *msg = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Xin chao cac ban</h1></body></html>";
                    send(client, msg, strlen(msg), 0);
                }
                
                
                close(client);
            }
            exit(0); 
        } else if (pid < 0) {
            perror("Loi fork");
        }
    }

    
    for (int i = 0; i < NUM_WORKERS; i++) {
        wait(NULL); 
    }

    close(listener);
    return 0;
}