#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

int read_full(int fd,char* buff,int n){

    while(n>0){
        
    }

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
        char buffer[1024] = { 0 };
        unsigned int bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);

        if(bytesRead>0){
            cout << "Message from client: " << buffer << endl;
        }
        else if(bytesRead==0)   cout<<"client disconnected"<<endl; 
        else{
            cerr << "Socket read error" << endl;
        }

        close(clientSocket);

    }


    return 0;
}
