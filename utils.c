#include "http/http.h"
#include "string.h"
#include "utils.h"

enum HttpMethod parseHttpMethod(const char* method){
		if (strcmp(method, "GET") == 0)    return GET;
    if (strcmp(method, "POST") == 0)   return POST;
    if (strcmp(method, "PUT") == 0)    return PUT;
    if (strcmp(method, "DELETE") == 0) return DELETE;

    return UNKNOWN;
}
