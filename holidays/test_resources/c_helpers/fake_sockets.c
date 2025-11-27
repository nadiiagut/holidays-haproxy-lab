#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>

typedef int (*orig_bind_type)(
        int sockfd, const struct sockaddr *addr, socklen_t addrlen
        );
typedef int (*orig_write_type)(int fd, const void *buf, size_t count);
char socket_bind_prefix[40] = "/tmp/fake_bind_socket_";

char* int_to_str(int value){
    // Implement itoa function
    char *tmp = malloc(sizeof(char));
    char *final = malloc(sizeof(char));
    int cnt = 0;
    int total;
    while (value != 0){
        tmp[cnt++] = (char)(48+(value % 10));
        value = value / 10;
    }
    total = cnt;
    for (int i=0; i < total; i++){
        final[i] = tmp[total-i-1];
    }
    final[total] = '\0';

    return final;
}


int bind(int sockfd, const struct sockaddr *addr, socklen_t addrlen){
    printf("[fake bind] Entering for descriptor: '%d'\n", sockfd);
    const char* env_code = getenv("fake_bind_code");
    const char* env_errno = getenv("fake_bind_errno");
    const char* sockfd_ch = int_to_str(sockfd);
    FILE *sockfd_file;

    orig_bind_type orig_bind;
    orig_bind = (orig_bind_type) dlsym(RTLD_NEXT, "bind");
    if (!env_code) {
        printf("[fake bind] Calling original bind command\n");
        return orig_bind(sockfd, addr, addrlen);
    }

    sockfd_file = fopen(strcat(socket_bind_prefix, sockfd_ch), "w");
    if (sockfd_file == NULL){
        printf("[fake bind] Unable to write to '/tmp/fake_bind_socket_%d'. Exiting.\n", sockfd);
        exit(1);
    } else {
        fprintf(sockfd_file, "%d", sockfd);
        fclose(sockfd_file);
    }

    if (env_errno){
        errno = atoi(env_errno);
    }
    printf("[fake bind] Exiting with code '%s'\n", env_code);
    return atoi(env_code);
}