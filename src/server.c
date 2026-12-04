#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>

#define CONNECTIONS 2
#define MESSAGE_LENGTH 300
#define TETROMINO_TYPE 7

typedef struct {
    pthread_mutex_t lock;
    pthread_cond_t all_ready;
    int players_count;
    int server_socket;
    int client_socket[CONNECTIONS];
} Sockets;

typedef struct {
    char seed[TETROMINO_TYPE];
    int player_id;
    Sockets* sockets;
} ThreadArgs;

static void
generate_random_bag(char bag[TETROMINO_TYPE])
{
    for (int i = 0; i < TETROMINO_TYPE; ++i)
    {
        bag[i] = (char)('0' + i);
    }

    for (int i = TETROMINO_TYPE - 1; i > 0; --i)
    {
        int j = rand() % (i + 1);
        char tmp = bag[i];
        bag[i] = bag[j];
        bag[j] = tmp;
    }
}

static void*
communicate_with_client(void* args)
{
    ThreadArgs* t_args = (ThreadArgs*)args;
    Sockets* sockets = t_args->sockets;
    int player_id = t_args->player_id;

    int server_socket = sockets->server_socket;
    char string[MESSAGE_LENGTH];
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);

    while (1)
    {
        printf("Aguardando Jogador %d conectar...\n", player_id + 1);
        int client_socket = accept(server_socket,
                (struct sockaddr*) &client_address, &client_address_length);
        if (client_socket < 0)
        {
            perror("accept error");
            break;
        }

        pthread_mutex_lock(&sockets->lock);
        sockets->client_socket[player_id] = client_socket;
        sockets->players_count += 1;
        printf("Jogador %d conectado! Total: %d\n", player_id + 1, sockets->players_count);

        if (sockets->players_count >= CONNECTIONS) {
            pthread_cond_broadcast(&sockets->all_ready);
        } else {
            while (sockets->players_count < CONNECTIONS) {
                pthread_cond_wait(&sockets->all_ready, &sockets->lock);
            }
        }
        pthread_mutex_unlock(&sockets->lock);

        printf("Jogador %d liberado para jogar!\n", player_id + 1);

        char printable[TETROMINO_TYPE + 1];
        memcpy(printable, t_args->seed, TETROMINO_TYPE);
        printable[TETROMINO_TYPE] = '\0';
        printf("SEED %s ENVIADA PARA O JOGADOR: %d\n", printable, player_id + 1);
        send(client_socket, t_args->seed, strlen(t_args->seed) * sizeof(char), 0);

        while (1)
        {
            int other_player_id = (player_id + 1) % CONNECTIONS;

            fd_set read_fds;
            FD_ZERO(&read_fds);
            FD_SET(client_socket, &read_fds);

            struct timeval timeout;
            timeout.tv_sec = 3;
            timeout.tv_usec = 0;

            int activity = select(client_socket + 1, &read_fds, NULL, NULL, &timeout);
            if (activity < 0) {
                perror("select error");
                break;
            }
            else if (activity == 0) {
                printf("Jogador %d parou de enviar updates (Timeout)!\n", player_id + 1);
                break;
            }

            int bytes = recv(client_socket, string, MESSAGE_LENGTH * sizeof(char), 0);
            if (bytes <= 0) 
            {
                printf("Jogador %d desconectado!\n", player_id + 1);
                break;
            }

            printf("Recebido do Jogador %d: %s\n", player_id + 1, string);

            send(sockets->client_socket[other_player_id], string, (strlen(string) + 1) * sizeof(char), 0);
            printf("Enviado para o Jogador %d: %s\n", other_player_id + 1, string);
        }

        int other_player_id = (player_id + 1) % CONNECTIONS;
        memset(string, 0, MESSAGE_LENGTH);
        send(sockets->client_socket[other_player_id], string, (strlen(string) + 1) * sizeof(char), 0);

        pthread_mutex_lock(&sockets->lock);
        sockets->client_socket[player_id] = -1;
        if (sockets->players_count > 0) {
            sockets->players_count -= 1;
        }
        pthread_mutex_unlock(&sockets->lock);

        close(client_socket);
    }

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
    pthread_t thread_id[CONNECTIONS];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    Sockets sockets = { 
        .players_count = 0,
        .server_socket = server_socket,
        .client_socket = { 0 },
        .lock = PTHREAD_MUTEX_INITIALIZER,
        .all_ready = PTHREAD_COND_INITIALIZER
    };

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    bzero((char*)&server_address, sizeof(server_address));        
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(atoi(argv[1]));
    server_address.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    listen(server_socket, CONNECTIONS);

    char seed[TETROMINO_TYPE];
    generate_random_bag(seed);
    printf("SEED CRIADA: %7s\n", seed);

    for(int i = 0; i < CONNECTIONS; ++i) 
    {
        ThreadArgs* t_args = malloc(sizeof(ThreadArgs));
        t_args->sockets = &sockets;
        t_args->player_id = i;

        memcpy(t_args->seed, seed, TETROMINO_TYPE);

        pthread_create(&thread_id[i], NULL, communicate_with_client, (void *)t_args);
    }

    for (int i = 0; i < CONNECTIONS; ++i)
    {
        pthread_join(thread_id[i], NULL);
    }

    close(server_socket);
    return 0;
}
