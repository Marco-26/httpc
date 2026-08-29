#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <arpa/inet.h>

const static char* delimiters = ":/";

typedef struct{
	char* protocol;
	char* host;
	int port;
	char* path;
} Request;

Request parseUrl(char* url, size_t urlSize);
void resolveHost(char*, char*);

int main(int argc, char* argv[])
{
	if(argc == 1)
		return 1;
	// PARSING THE REQUEST
	char* url = argv[1];
	size_t strLength = strlen(url);

	Request request = parseUrl(url, strLength);

	//Obtaining IP address from dns
	char IP[INET_ADDRSTRLEN];
	resolveHost(request.host, IP);

	printf("IP resolved: %s", IP);
}

Request parseUrl(char* url, size_t size){
	char *currentToken = strtok(url, delimiters);

	int index = 0;

	char *protocol;
	char *host;
	int port;
	char *path;

	while(currentToken != NULL){
		switch(index){
			case 0:
				protocol = (char *) malloc(sizeof(char) * strlen(currentToken));
				protocol = currentToken;
				break;
			case 1:
				host = (char *) malloc(sizeof(char) * strlen(currentToken));
				host = currentToken;
				break;
			case 2:
				port = atoi(currentToken);
				break;
			case 3:
				path = (char *) malloc(sizeof(char) * strlen(currentToken));
				path = currentToken;
				break;
		}

		currentToken = strtok(NULL, delimiters);
		index++;
	}

	return (Request) {
		.protocol = protocol,
		.host = host,
		.port = port,
		.path = path
	};
}

void resolveHost(char* host, char* ip){
	printf("Resolving host: %s\n", host);
	struct addrinfo *res;
	struct addrinfo hints;

	hints.ai_family = AF_INET;
	hints.ai_socktype = 0;
	hints.ai_protocol = 0;
	hints.ai_flags = 0;

	int s = getaddrinfo(host, NULL, &hints, &res);

	if(s != 0){
		fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
		return;
	}

	struct sockaddr_in *ipv4 = (struct sockaddr_in *)res->ai_addr;

	const char *r = inet_ntop(AF_INET, &ipv4->sin_addr, ip, INET_ADDRSTRLEN);

	if(r != NULL){
		return;
	}

	perror("inet_ntop");
	freeaddrinfo(res);
}
