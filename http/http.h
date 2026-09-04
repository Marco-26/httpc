#ifndef HTTP_H
#define HTTP_H

#include <netinet/in.h>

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
	DELETE,
	UNKNOWN
};

extern const char* HttpMethodStrings[];

void createHttpRequest(enum HttpMethod method, char* path, char ip[INET_ADDRSTRLEN], int port, char requestString[4096]);

#endif
