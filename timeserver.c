#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h> 

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Sai cu phap! Su dung: %s <port>\n", argv[0]);
        return 1;
    }

    int port = atoi(argv[1]);
    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listener == -1) return 1;

    int opt = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(listener, (struct sockaddr *)&addr, sizeof(addr)) < 0) return 1;
    if (listen(listener, 10) < 0) return 1;

    printf("Time Server (Multiprocess) dang lang nghe o cong %d...\n", port);
    signal(SIGCHLD, SIG_IGN);

    while (1) {
        int client_sock = accept(listener, NULL, NULL);
        if (client_sock == -1) continue;

        printf("Co client ket noi. Dang phuc vu tren PID: %d\n", getpid());
        pid_t pid = fork();

        if (pid == 0) {
            close(listener); 

            char buf[1024];
            int n_recv = recv(client_sock, buf, sizeof(buf) - 1, 0);
            
            if (n_recv > 0) {
                buf[n_recv] = '\0';
                buf[strcspn(buf, "\r\n")] = 0;

                char command[64] = {0};
                char format[64] = {0};
                
                
                int parsed = sscanf(buf, "%63s %63s", command, format);

                if (parsed == 2 && strcmp(command, "GET_TIME") == 0) {
                    
                    
                    time_t t = time(NULL);
                    struct tm *tm_info = localtime(&t);
                    char time_str[128];
                    int is_valid_format = 1;

                    
                    if (strcmp(format, "dd/mm/yyyy") == 0) {
                        strftime(time_str, sizeof(time_str), "%d/%m/%Y\n", tm_info);
                    } 
                    else if (strcmp(format, "dd/mm/yy") == 0) {
                        strftime(time_str, sizeof(time_str), "%d/%m/%y\n", tm_info);
                    } 
                    else if (strcmp(format, "mm/dd/yyyy") == 0) {
                        strftime(time_str, sizeof(time_str), "%m/%d/%Y\n", tm_info);
                    } 
                    else if (strcmp(format, "mm/dd/yy") == 0) {
                        strftime(time_str, sizeof(time_str), "%m/%d/%y\n", tm_info);
                    } 
                    else {
                        is_valid_format = 0;
                        char *err_fmt = "=> Loi: Dinh dang thoi gian khong duoc ho tro!\n";
                        send(client_sock, err_fmt, strlen(err_fmt), 0);
                    }

                    
                    if (is_valid_format) {
                        send(client_sock, time_str, strlen(time_str), 0);
                    }

                } else {
                    
                    char *err_cmd = "=> Loi: Sai cu phap. Hay dung: GET_TIME [format]\n";
                    send(client_sock, err_cmd, strlen(err_cmd), 0);
                }
            }
            
            
            close(client_sock);
            exit(0); 

        } else if (pid > 0) {
            close(client_sock);
        } else {
            perror("Loi fork");
        }
    }

    close(listener);
    return 0;
}