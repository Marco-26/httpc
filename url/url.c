#include "url.h"
#include <stdlib.h>
#include <string.h>

const char* delimiters = ":/";

Request parseUrl(char* url){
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