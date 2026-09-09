#include "url.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

const char* delimiters = ":/";

Request parseUrl(char* url){
	char *currentToken = strtok(url, delimiters);

	int index = 0;

	char *protocol = NULL;
	char *host = NULL;
	int port = 0;
	char *path = NULL;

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
				if(port == 0){
					if(strcmp(host, "localhost") == 0){
						printf("Port is needed when host is localhost\n");
						exit(EXIT_FAILURE);
					}

					if(strcmp(protocol, "http") == 0){
						port = 80;
					}

					if(strcmp(protocol, "https") == 0){
						port = 443;
					}

					// in case the third is the actual path and not port
					path = (char *) malloc(sizeof(char) * strlen(currentToken));
					path = currentToken;
				}
				break;
			case 3:
				path = (char *) malloc(sizeof(char) * strlen(currentToken));
				path = currentToken;
				break;
		}

		currentToken = strtok(NULL, delimiters);
		index++;
	}

	if(path == NULL){
		path = "";
	}


	return (Request) {
		.protocol = protocol,
		.host = host,
		.port = port,
		.path = path
	};
}
