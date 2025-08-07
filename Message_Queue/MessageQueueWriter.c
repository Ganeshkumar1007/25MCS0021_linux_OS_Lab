#include<stdio.h> 
#include<stdio.h> 
#include<sys/ipc.h> 
#include<sys/msg.h> 
#include<sys/types.h> 
#include<string.h> 
#include<stdlib.h> 


int  main()
{
    key_t key = 100;
    struct msgBufferTemplate {
        long int mtype;
        char message[50];

    };
    struct msgBufferTemplate msgBuffer;
    int msgQID;
    msgQID = msgget(key, IPC_CREAT | 0666);
    if (msgQID < 0) {
        perror("msgget");
        exit(-1);
    }
    printf("The message queue is created with ID : %d\n", msgQID);
    msgBuffer.mtype = 1;
    strcpy(msgBuffer.message, "Hello message from writer(25MCS0021)");
    if (msgsnd(msgQID, &msgBuffer, strlen(msgBuffer.message) + 1, IPC_NOWAIT) < 0)
    {
        perror("msgsnd");
        exit(-1);
    }
    printf("The message has been sent successfully\n");
    return 0;
}