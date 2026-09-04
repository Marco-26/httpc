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
	if(argc == 1){
		printf("Please provide an URL\n");
		return 1;
	}

	const enum HttpMethod httpMethod = getHttpMethodFromArgs(argc, argv);
	if(httpMethod == UNKNOWN){
		printf("Incorrect usage of -X. Unknown http method\n");
		exit(EXIT_FAILURE);
	}

	// PARSING THE REQUEST
	char* url = httpMethod ? argv[3] : argv[1];

	Request request = parseUrl(url);

	//Obtaining IP address from dns
	resolveHost(request.host, request.ip);

	printf("IP resolved: %s\n", request.ip);

	// Connect over TCP to host
	int sockfd = createTCPConnection(request.ip, request.port);

	// Make the request
	char requestStr[4096] = {0};
	createHttpRequest(httpMethod, request.path, request.ip, request.port, requestStr);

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
