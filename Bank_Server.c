/**********************************************
*  Filename: Bank_Server.c
*  Description: Banking Server using TCP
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
#include <time.h>

// define some constants 
#define MAX_ACCOUNTS 200
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "192.168.193.167" //"127.0.0.1" $hostname -I
#define BUFLEN 256
#define SERVER_PORT 1234

char line[BUFLEN];
struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, n;
socklen_t len;

struct Account {
        int num;
        double balance;
        //char* name;
    };

int server_init();
int withdraw(struct Account* accounts, int accountNum, double amount);
int deposit(struct Account* accounts, int accountNum, double amount);
void write_to_log(FILE* fp, int accountNum, char *command, double amount, double balance);

int main(void){
    //initializing accounts array
    struct Account accounts[MAX_ACCOUNTS];
    for (int i=0; i<MAX_ACCOUNTS; i++){
        accounts[i].num = i;
        accounts[i].balance = 0;
    }

    char line[MAX];
    FILE *fp; //filepointer to transcript log
    fp = fopen("transcriptlog.txt", "w");
    if (!fp){
        fputs("Error opening transcript log\n", stderr);
        exit(1);
    }

    server_init();

    while (1) { //Try to accept a client request
        printf("server: accepting new connection ...\n");
        len = sizeof(client_addr);
        csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
        if (csock < 0){
            printf("server accept error \n");
        }
    
        printf("server accepted a client connection from \n");
        printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
  

        while(1) {
            int clientNum = 0;

            n = read(csock, &clientNum, sizeof(int));
            if (n <= 0){
                printf("server client died, server loops\n");
                close(csock);
                break;
            }

            //validate account number
            if(clientNum < 0 || clientNum >= MAX_ACCOUNTS){
                clientNum = 0;
            }
            
            // show the account info
            sprintf(line, "Account #: %d with a balance $%.2f\n", clientNum, accounts[clientNum].balance);
            printf("%s\n", line);
            
            // write back to client
            n = write(csock, line, MAX);

            //Prompt
            sprintf(line, "Enter command (withdraw, deposit, balance, exit): ");
            printf("%s", line);
            n = write(csock, line, MAX);


            //Get Command
            n = read(csock, line, MAX);
            if (n <= 0){
                printf("server client died, server loops\n");
                close(csock);
                break;
            }
            line[MAX-1] = '\0'; //ensure null terminator
            
            if (!strcmp(line, "withdraw")){
                printf("Withdrawing.\n");
                //prompt amount
                double amount;
                n = read(csock, &amount, sizeof(double));
                if (n <= 0){
                    printf("server client died, server loops\n");
                    close(csock);
                    break;
                }

                if (!withdraw(accounts, clientNum, amount)){
                    sprintf(line, "Account #: %d updated balance of $%.2f\n", clientNum, accounts[clientNum].balance);
                    write_to_log(fp, clientNum, "Withdrawal", amount, accounts[clientNum].balance);
                } else {
                    sprintf(line, "Account #: %d insufficient funds, mantained balance of $%.2f\n", clientNum, accounts[clientNum].balance);
                    write_to_log(fp, clientNum, "Failed Withdrawal", amount, accounts[clientNum].balance);
                }
                write(csock, line, MAX);
            } else if (!strcmp(line, "deposit")){
                printf("Depositing.\n");
                //prompt amount
                double amount;
                n = read(csock, &amount, sizeof(double));
                if (n <= 0){
                    printf("server client died, server loops\n");
                    close(csock);
                    break;
                }

                if (!deposit(accounts, clientNum, amount)){
                    sprintf(line, "Account #: %d updated balance of $%.2f\n", clientNum, accounts[clientNum].balance);
                    write_to_log(fp, clientNum, "Deposit", amount, accounts[clientNum].balance);
                } else {
                    sprintf(line, "Cannot deposit negative funds\n");
                    write_to_log(fp, clientNum, "Failed Deposit", amount, accounts[clientNum].balance);
                }

                write(csock, line, MAX);
            } else if (!strcmp(line, "balance")){
                printf("Checking Balance.\n");
                sprintf(line, "Account #: %d with a balance $%.2f\n", clientNum, accounts[clientNum].balance);
                write_to_log(fp, clientNum, "Check Balance", 0, accounts[clientNum].balance);
                write(csock, line, MAX);
            } else if (!strcmp(line, "exit")){
                printf("Client exited, server shutting down\n");
                close(csock);
                close(mysock);
                fclose(fp);
                exit(0);
            } else {
                sprintf(line, "Invalid Command.\n");
                printf("%s", line);
                write(csock, line, MAX);
            }
        }
    }

    close(csock);
    fclose(fp);
    return 0;
}

int server_init()
{
  printf("create stream socket\n");
  mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (mysock < 0)
  {
    printf("socket call failed\n");
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(SERVER_PORT);
  printf("bind the socket");
  r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("bind failed\n");
  }
  printf("server is listening  ...\n");
  listen(mysock, 5); // queue length of 5
  printf("server init done\n");
  return 0;
}

int withdraw(struct Account* accounts, int accountNum, double amount){
    if (amount > accounts[accountNum].balance || amount < 0){
        return -1;
    }
    accounts[accountNum].balance -= amount;
    return 0;
}

int deposit(struct Account* accounts, int accountNum, double amount){
    if (amount < 0){
        return -1;
    }
    accounts[accountNum].balance += amount;
    return 0;
}

void write_to_log(FILE* fp, int accountNum, char *command, double amount, double balance){
    time_t now = time(NULL);
    char *time_str = ctime(&now);
    if (!strcmp(command, "Check Balance")){
        fprintf(fp, "%s - Account: %d - %s - Balance: $%.2f\n", time_str, accountNum, command, balance);
    } else {
        fprintf(fp, "%s - Account: %d - %s - Amount: $%.2f - Balance: $%.2f\n", time_str, accountNum, command, amount, balance);
    }
}