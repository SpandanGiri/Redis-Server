#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

int read_full(int fd,char* buff,int n){

    while(n>0){
        ssize_t rv = read(fd,buff,n);
        if(rv<=0)    return -1;
        buff+=rv;
        n-=rv;
    }

    return 0;

}

int write_full(int fd,char* buff,int n){

    while(n>0){
        ssize_t rv = write(fd,buff,n);
        if(rv<=0)    return -1;
        buff+=rv;
        n-=rv;
    }

    return 0;

}


int oneRequest(int clientSocket){

    //read 4 bytes  for len of msg

    int len=0;
    char headerBuffer[4] = {0};

    if(read_full(clientSocket,headerBuffer,4)<0)    return -1;

    uint32_t len=0;
    memcpy(&len,headerBuffer,4);

    char msg[4096]={0};

    if(read_full(clientSocket,msg,len)<0){
        return -1;
    }
    cout << "Client : " << msg << endl;

    char * successRespone = "Msg Received";
    uint32_t respLen = strlen(successRespone);

    if(write_full(clientSocket,(char*)&respLen,4)<0)    return -1;
    if(write_full(clientSocket,successRespone,respLen)<0)   return -1;

    return 0;

}

int main()
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddress,
         sizeof(serverAddress));


    listen(serverSocket, 5);

    cout<<"listening ..."<<endl;

    while(true){

        int clientSocket = accept(serverSocket,nullptr,nullptr); 
        
        if(clientSocket<0){
            cerr<<"Failed to accept client connection "<<endl;
            continue;
        }
        
        while(true){
            int err = oneRequest(clientSocket);
            if(err<0){
                break;
            }
        }

        close(clientSocket);

    }


    return 0;
}
