#include "conn.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <stdio.h>
int createTCPConnection(char* host, int port){
	int sockfd = socket(AF_INET, SOCK_STREAM, 0);
	
	struct sockaddr_in servaddr = {0};
	
	if(sockfd == -1){
		perror("socket");
		exit(EXIT_FAILURE);
	}

	printf("Socket created successfully with host: %s\n", host);
	
	servaddr.sin_family = AF_INET;
	servaddr.sin_addr.s_addr = inet_addr(host);
	servaddr.sin_port = htons (port);

	if(connect(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) == -1){
		perror("connect");
		exit(EXIT_FAILURE);
	}

	printf("Successfully connected via socket to host: %s\n", host);
	return sockfd;
}
