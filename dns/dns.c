#include "dns.h"

#include <netdb.h>
#include <stdlib.h>
#include <stdio.h>
#include <arpa/inet.h>

void resolveHost(char* host, char ip[INET_ADDRSTRLEN]){
	printf("Resolving host: %s\n", host);
	struct addrinfo *res;
	struct addrinfo hints = {0};

	hints.ai_family = AF_INET;
	hints.ai_socktype = 0;
	hints.ai_protocol = 0;
	hints.ai_flags = 0;

	int s = getaddrinfo(host, NULL, &hints, &res);

	if(s != 0){
		fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
		exit(EXIT_FAILURE);
	}

	struct sockaddr_in *ipv4 = (struct sockaddr_in *)res->ai_addr;

	const char *r = inet_ntop(AF_INET, &ipv4->sin_addr, ip, INET_ADDRSTRLEN);

	if(r == NULL){
		perror("inet_ntop");
		exit(EXIT_FAILURE);
	}

	freeaddrinfo(res);
}