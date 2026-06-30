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

int write_full(int fd,const char* buff,int n){

    while(n>0){
        ssize_t rv = write(fd,buff,n);
        if(rv<=0)    return -1;
        buff+=rv;
        n-=rv;
    }

    return 0;

}


int main()
{
    // creating socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // specifying address
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // sending connection request
    if(connect(clientSocket, (struct sockaddr*)&serverAddress,
            sizeof(serverAddress))<0){
                cerr << "Connection failed" << endl;
            }

    
    //prepare msg

    const char* message = "Hello, server!";
    uint32_t len = strlen(message);

    if(write_full(clientSocket,(const char*)&len,4)<0){
        cerr << "Failed to send header" << endl;
        close(clientSocket);
        return 1;
    }

    if(write_full(clientSocket,message,len)<0){
        cerr << "Failed to send msg" << endl;
        close(clientSocket);
        return 1;
    }

    uint32_t response_len = 0;

    if(read_full(clientSocket,(char *)&response_len,4)<0){
        cerr << "Failed to read response len" << endl;
        close(clientSocket);
    }

    if (response_len > 4096) {
        cerr << "Server response too large" << endl;
        close(clientSocket);
        return 1;
    }

    char response[4096]={0};
    

    if(read_full(clientSocket,response,response_len)<0){
        cerr << "Failed to read response msg" << endl;
        close(clientSocket);
    }

    cout<<"Server repsone : "<<response<<endl;
    close(clientSocket);

    return 0;
}
