#include "http.h"
#include <stdio.h>

const char* HTTP_VERSION = "HTTP/1.1";

const char* HttpMethodStrings[] = {
	"GET",
	"POST",
	"PUT",
	"DELETE"
};


//Example HTTP/1.1 request
//GET /hello HTTP/1.1\r\n
//Host: localhost:8080\r\n
//Connection: close\r\n
//\r\n
void createHttpRequest(enum HttpMethod method, char* path, char ip[INET_ADDRSTRLEN], int port, char requestString[4096]){
	snprintf(requestString, 4096, "%s /%s %s\r\nHost: %s:%d\r\nConnection: close\r\n\r\n", HttpMethodStrings[method], path, HTTP_VERSION, ip, port);
}