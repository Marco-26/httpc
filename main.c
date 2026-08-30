#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>

const char* delimiters = ":/";
const char* HTTP_VERSION = "HTTP/1.1";

typedef struct{
	char* protocol;
	char* host;
	int port;
	char* path;
	char ip[INET_ADDRSTRLEN];
} Request;

enum HttpMethod {
	GET,
	POST,
	PUT,
	DELETE
};

const char* HttpMethodStrings[] = {
	"GET",
	"POST",
	"PUT",
	"DELETE"
};

Request parseUrl(char* url, size_t urlSize);
void resolveHost(char*, char[INET_ADDRSTRLEN]);
int createTCPConnection(char*, int);
void createRequest(enum HttpMethod method, char* path, char ip[INET_ADDRSTRLEN], int port, char requestString[4096]);

int main(int argc, char* argv[])
{
	if(argc == 1)
		return 1;

	// PARSING THE REQUEST
	char* url = argv[1];
	size_t strLength = strlen(url);

	Request request = parseUrl(url, strLength);

	//Obtaining IP address from dns
	resolveHost(request.host, request.ip);

	printf("IP resolved: %s\n", request.ip);

	// Connect over TCP to host
	int sockfd = createTCPConnection(request.ip, request.port);

	// Make get request
	char requestStr[4096] = {0};
	createRequest(GET, request.path, request.ip, request.port, requestStr);

	// send request
	if(send(sockfd, requestStr, sizeof(requestStr), 0) == -1){
		perror("send");
		exit(EXIT_FAILURE);
	}

	printf("Successfully sent the following request:\n%s\n", requestStr);
	printf("\n");
	
	char responseBuffer[4096] = {0};

	while(recv(sockfd, responseBuffer,4096, 0)){
		printf("Response from server:\n%s\n", responseBuffer);
	}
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

void resolveHost(char* host, char ip[INET_ADDRSTRLEN]){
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
	servaddr.sin_port = htons(port);

	if(connect(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) == -1){
		perror("connect");
		exit(EXIT_FAILURE);
	}

	printf("Successfully connected via socket to host: %s\n", host);
	return sockfd;
}

//Example HTTP/1.1 request
//GET /hello HTTP/1.1\r\n
//Host: localhost:8080\r\n
//Connection: close\r\n
//\r\n
void createRequest(enum HttpMethod method, char* path, char ip[INET_ADDRSTRLEN], int port, char requestString[4096]){
	snprintf(requestString, 4096, "%s /%s %s\r\nHost: %s:%d\r\nConnection: close\r\n\r\n", HttpMethodStrings[method], path, HTTP_VERSION, ip, port);
}