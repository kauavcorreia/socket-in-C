#include <arpa/inet.h>
#include <ctype.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>  
#include <string.h>
#include <sys/socket.h>
#include <unistd.h> 

#define CARR_MAP_IMPLEMENTATION
#include "map.h"

#define CARR_SV_IMPLEMENTATION
#include "sv.h"

#define BUFF_SIZE 100
#define PORT 8080
    
typedef struct sockaddr     sockaddr;
typedef struct sockaddr_in sockaddr_in;
typedef struct in_addr      in_addr;

int main(){

    // inicia socket com protocolo TCP/IPV4
    int serv = socket(AF_INET, SOCK_STREAM, 0); 
    if(serv == -1) {
        printf("ERROR : couldn't open socket %s\n" , strerror(errno));
        exit(1);
        
    }
    //estrutura que armazena endereco do socket
    sockaddr_in addr = (sockaddr_in){
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr = (in_addr) {
            .s_addr = htonl(INADDR_ANY),
        },
    };

// atribui IP e porta ao socket idependente do seu tamanho
socklen_t addr_len = sizeof(addr);
int err = bind(serv, (const sockaddr*)&addr, addr_len);
if(err != 0){
    printf("ERROR : couldn't bind socket to addr: %s\n" , strerror(errno));
    goto finish;
}
// le e tenta aceitar conexoes no servidor : 10 backlogs
listen(serv, 10); 

//verifica conexao do cliente no servidor
while(true){
    int conn = accept(serv, NULL, NULL);
    if(err != 0){
        printf("ERROR : failed to accept connection: %s\n", strerror(errno));
        goto finish;
    }

    char buf[BUFF_SIZE + 1];
    int n;
    do{
        //verifica se tem conteudo a ser lido
        n = read(conn,&buf,BUFF_SIZE);
        if(n <= 0) break;

        //limpa bytes extras no buffer
        while(isspace(buf[n])&& n >= 0){n--;}
        buf[n+1] = '\0';

        if(strncmp(buf,"stop",4)==0) {
            goto finish;
        };
    
        printf("> buf: '%.*s'\n", n, buf);
    } while (n > 0);

}
finish:
    close(serv);
    printf("hello server : socket = %d\n" , serv);
}



