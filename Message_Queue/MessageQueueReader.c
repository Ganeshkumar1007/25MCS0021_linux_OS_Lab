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
    msgQID = msgget(key, 0666);
    if (msgQID < 0) {
        perror("msgget");
        exit(-1);
    }
    printf("The message queue is created with ID : %d\n", msgQID);
    if (msgrcv(msgQID, &msgBuffer, sizeof(msgBuffer.message), 1, IPC_NOWAIT) < 0)
    {
        perror("msgrcv");
        exit(-1);
    }
    printf("The message read from the queue is ... %s \n", msgBuffer.message);
    return 0;
}