#ifndef DNS_H
#define DNS_H

#include <netinet/in.h>

void resolveHost(char*, char[INET_ADDRSTRLEN]);

#endif