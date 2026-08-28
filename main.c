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
				protocol = (char *) malloc(sizeof(char) * strlen(currentToken));
				protocol = currentToken;
				break;
			case 1:
				dns = (char *) malloc(sizeof(char) * strlen(currentToken));
				dns = currentToken;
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
		.dns = dns,
		.port = port,
		.path = path
	};
}
