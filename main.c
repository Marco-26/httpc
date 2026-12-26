#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "http/http.h"
#include "dns/dns.h"
#include "url/url.h"
#include "conn/conn.h"
#include "utils.h"

int main(int argc, char* argv[])
{
	enum HttpMethod httpMethod = GET;
	char* url = NULL;

	for(int i = 1; i < argc; i++){
		if(strcmp(argv[i], "-X") != 0){
			url = argv[i];
		} else if(i + 1 < argc){
			httpMethod = parseHttpMethod(argv[++i]);
		} else {
			httpMethod = UNKNOWN;
		}
	}

	if(url == NULL || httpMethod == UNKNOWN){
		fprintf(stderr, "Usage: httpc [-X GET|POST|PUT|DELETE] <url>\n");
		exit(EXIT_FAILURE);
	}

	Request request = parseUrl(url);

	//Obtaining IP address from dns
	resolveHost(request.host, request.ip);

	printf("IP resolved: %s\n", request.ip);

	// Connect over TCP to host
	int sockfd = createTCPConnection(request.ip, request.port);

	// Make the request
	char requestStr[4096] = {0};
	createHttpRequest(httpMethod, request.path, request.host, request.port, requestStr);

	// send request
	if(send(sockfd, requestStr, strlen(requestStr), 0) == -1){
		perror("send");
		exit(EXIT_FAILURE);
	}

	printf("Successfully sent the following request:\n%s\n", requestStr);
	printf("\n");

	ssize_t n;
	char responseBuffer[4096] = {0};
	while((n = recv(sockfd, responseBuffer, sizeof(responseBuffer), 0)) > 0){
		fwrite(responseBuffer, 1, n, stdout);
	}
	if(n == -1){ perror("recv"); exit(EXIT_FAILURE); }
}
