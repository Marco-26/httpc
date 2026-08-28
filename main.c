#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const static char* delimiters = ":/";

typedef struct{
	char* protocol;
	char* dns;
	int port;
	char* path;
} Request;

Request parseUrl(char* url, size_t urlSize);

int main(int argc, char* argv[])
{
	// PARSING THE REQUEST
	char* url = argv[1];
	size_t strLength = strlen(url);

	Request request = parseUrl(url, strLength);

	printf("%s\n", request.protocol);
	printf("%s\n", request.dns);
	printf("%d\n", request.port);
	printf("%s\n", request.path);

	//Obtaining IP address from dns
}

Request parseUrl(char* url, size_t size){
	char *currentToken = strtok(url, delimiters);

	int index = 0;

	char *protocol;
	char *dns;
	int port;
	char *path;

	while(currentToken != NULL){
		switch(index){
			case 0:
				printf("%s\n", currentToken);
				protocol = (char *) malloc(sizeof(char) * strlen(currentToken));
				protocol = currentToken;
				currentToken = strtok(NULL, delimiters);
				index++;
				break;
			case 1:
				printf("%s\n", currentToken);
				dns = (char *) malloc(sizeof(char) * strlen(currentToken));
				dns = currentToken;
				currentToken = strtok(NULL, delimiters);
				index++;
				break;
			case 2:
				printf("%s\n", currentToken);
				port = atoi(currentToken);
				currentToken = strtok(NULL, delimiters);
				index++;
				break;
			case 3:
				printf("%s\n", currentToken);
				path = (char *) malloc(sizeof(char) * strlen(currentToken));
				path = currentToken;
				currentToken = strtok(NULL, delimiters);
				index++;
				break;
		}
		break;
	}

	return (Request) {
		.protocol = protocol,
		.dns = dns,
		.port = port,
		.path = path
	};
}
