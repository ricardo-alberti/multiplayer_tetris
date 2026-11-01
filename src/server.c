#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
//#include "tetris.h"

#define CONNECTIONS 2
#define MESSAGE_LENGTH 300
#define PLAYER_NAME_LENGTH 16

typedef struct {
        int players_count;
        int* server_socket;
        int client_socket[CONNECTIONS];
} Sockets;

typedef struct {
        Sockets* sockets;
        int player_id;
} ThreadArgs;

void*
communicate_with_client(void* args)
{
        ThreadArgs* t_args = (ThreadArgs*)args;
        Sockets* sockets = t_args->sockets;
        int player_id = t_args->player_id;
        
        int client_socket = sockets->client_socket[player_id];
        char string[MESSAGE_LENGTH];

        while (sockets->players_count < CONNECTIONS)
        {
                usleep(10000); 
        }

        printf("Jogador %d liberado para jogar!\n", player_id + 1);

        strcpy(string, "12345");
        send(client_socket, string, (strlen(string) + 1) * sizeof(char), 0);
        printf("SEED ENVIADA PARA O JOGADOR: %d\n", player_id + 1);

        while (1)
        {
                //PlayerState state;
                int bytes = recv(client_socket, string, MESSAGE_LENGTH * sizeof(char), 0);
                if (bytes <= 0) 
                {
                    printf("Jogador %d desconectado!\n", player_id + 1);
                    break;
                }

                printf("Recebido do Jogador %d: %s\n", player_id + 1, string);
                //deserialize_string_to_player_state(string, &state);
                //print_player_state(&state);

                //send to the other player
                int other_player_id = (player_id + 1) % CONNECTIONS;
                send(sockets->client_socket[other_player_id], string, (strlen(string) + 1) * sizeof(char), 0);
                printf("Enviado para o Jogador % d: %s\n", other_player_id + 1, string);
        }

        close(client_socket);
        free(t_args);
        return NULL;
}

int
main(int argc, char **argv)
{
        if (argc != 2)
        {
                printf("%s <server_port>\n", argv[0]);
                return 1;
        }

        struct sockaddr_in server_address;
        int server_socket;
        int client_socket[CONNECTIONS];
        pthread_t thread_id[CONNECTIONS];

        Sockets sockets = { 
                .players_count = 0,
                .server_socket = &server_socket,
                .client_socket = { 0 },
        };

        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        
        int opt = 1;
        setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        bzero((char*)&server_address, sizeof(server_address));        
        server_address.sin_family = AF_INET;
        server_address.sin_port = htons(atoi(argv[1]));
        server_address.sin_addr.s_addr = INADDR_ANY;

        bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
        listen(server_socket, CONNECTIONS);

        for (int i = 0; i < CONNECTIONS; ++i)
        {
                struct sockaddr_in client_address;
                socklen_t client_address_length = sizeof(client_address);

                printf("Aguardando Jogador %d conectar...\n", i + 1);
                client_socket[i] = accept(server_socket, (struct sockaddr*) &client_address, &client_address_length);
               
                sockets.client_socket[i] = client_socket[i];
                sockets.players_count += 1;
                printf("Jogador %d conectado! Total: %d\n", i + 1, sockets.players_count);

                ThreadArgs* t_args = malloc(sizeof(ThreadArgs));
                t_args->sockets = &sockets;
                t_args->player_id = i;

                pthread_create(&thread_id[i], NULL, communicate_with_client, (void *)t_args);
        }

        for (int i = 0; i < CONNECTIONS; ++i)
        {
                pthread_join(thread_id[i], NULL);
        }

        close(server_socket);
        return 0;
}
