# Lab14-Networking Banking Application
CPE2600 - 121 \
Gabi Heuser

## Description
A client/server banking application using TCP sockets. The client sends requests and the server handles the transactions and keeps a running balance for each account.

## Compilation
1. Use provided Makefile by entering `make` in terminal.
2. In one terminal use `./server` to open the server.
3. In another terminal use `./client` to access the server and begin banking.

## Usage
1. Enter an account number (0-199).
2. Enter a command: `withdraw`, `deposit`, `balance`, or `exit`.
3. For `withdraw` and `deposit`, enter an amount when asked.
4. Entering `exit` closes both the client and the server.

All accounts start with a balance of $0.00.

## Transaction Log
The server writes every transaction to `transcriptlog.txt`. Each entry has the date and time, account number, action, amount, and ending balance. The log is overwritten each time the server starts.

## Specifications
Using TCP
