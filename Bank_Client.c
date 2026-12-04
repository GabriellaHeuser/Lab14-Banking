/**********************************************
*  Filename: Bank_Client.c
*  Description: Banking client using TCP
*  Author: Gabi Heuser
*  Date: 12/3/26
***********************************************/  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

//constants
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"//"192.168.24.27" //"127.0.0.1" $hostname -I
#define BUFLEN 256
#define SERVER_PORT 1234

char buffer[BUFLEN];
struct sockaddr_in server_addr;
int sock, r;


int client_init();

int main(void){
    client_init();
    int num;
    int n;

    while (1) {
        printf("Enter account #: ");
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            if (strcmp(buffer, "exit\n") == 0) {
                break;
            }
            if (sscanf(buffer, "%d", &num) == 1) {
                if (num <= 0 || num > 200) {
                    printf("Error, account numbers must be 1-200\n");
                } else {
                    write(sock, &num, sizeof(int));
                    n = read(sock, buffer, BUFLEN);
                    if (n > 0) {
                        printf("%s", buffer);
                    }
                }
            } else {
                printf("Error, account numbers must be integers.\n");
            }
        }
    }

    close(sock);
    return 0;

}

int client_init()
{
  printf("create stream socket\n");
  sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (sock < 0)
  {
    printf("socket call failed\n");
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
  //server_addr.sin_addr.s_addr = htonl(INADDR_ANY);//**********
  server_addr.sin_port = htons(SERVER_PORT);
  printf("connect to server");
  r = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("connect failed\n");
  }
  printf("connected ok  ...\n");
  
  printf("client init done\n");
}