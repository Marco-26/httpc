#include "http/http.h"

enum HttpMethod getHttpMethodFromArgs(int argc, char* argv[]);
enum HttpMethod parseHttpMethod(const char* method);
