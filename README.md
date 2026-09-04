# httpc

A minimal HTTP/1.1 client written from scratch in C, with no HTTP library.

I write web software, and I realised I could not explain what actually happens
when I call `fetch()`. So I wrote the layer underneath it: URL parsing, DNS
resolution, a raw TCP socket, and an HTTP request typed out by hand as bytes on
the wire.

The main thing I took away is that HTTP is not a technology so much as a text
format. There is no magic layer. It is this, on a socket:

```
GET /hello HTTP/1.1\r\n
Host: example.com:80\r\n
Connection: close\r\n
\r\n
```

## Build

```sh
make
```

Or without make:

```sh
cc -Wall -Wextra -std=c11 -o httpc \
   main.c utils.c url/url.c dns/dns.c conn/conn.c http/http.c
```

## Usage

```sh
./httpc http://example.com/index.html
./httpc -X POST http://127.0.0.1:8080/api
```

`-X` sets the HTTP method (`GET`, `POST`, `PUT`, `DELETE`). Defaults to `GET`.
If no port is given it defaults to 80 for `http`, but a path is currently
required — `http://example.com` on its own is not handled yet, only
`http://example.com/index.html`.

## How it works

Six steps, one per module:

| Step | Module | What happens |
|---|---|---|
| 1. Parse the URL | `url/` | Split `http://host:port/path` into its parts |
| 2. Resolve the host | `dns/` | `getaddrinfo()` turns the hostname into an IP |
| 3. Open a socket | `conn/` | `socket()` + `connect()` — a plain TCP stream |
| 4. Build the request | `http/` | Format the request line and headers as text |
| 5. Send | `main.c` | `send()` the bytes |
| 6. Read the reply | `main.c` | `recv()` in a loop until the server closes |

Every layer above this — HTTP libraries, `fetch()`, your browser's network tab —
is built on those same six steps.

## Current limitations

This is a learning project and the scope is deliberately narrow:

- **No TLS.** `https://` URLs are not supported. This is the next thing I'm building.
- **Single-segment paths only.** `/api/v1/users` is not parsed correctly yet.
- **No response parsing.** The reply is printed raw; status codes, headers,
  `Content-Length` and chunked transfer encoding are not interpreted.
- **No request bodies.** `POST` and `PUT` send headers only.
- **No redirects, no keep-alive, no cookies, no compression.**
- **IPv4 only,** and only the first address returned by DNS is tried.
- **Error handling on malformed input is incomplete.** Unusual URLs may not be
  rejected cleanly.

## Roadmap

- [ ] Harden the URL parser and handle multi-segment paths and query strings
- [ ] Proper argument parsing instead of positional `argv` access
- [ ] Parse the response: status line, headers, `Content-Length`, chunked encoding
- [ ] Abstract the connection layer so the transport can be swapped
- [ ] TLS via OpenSSL, with SNI and real certificate verification
- [ ] Follow redirects
- [ ] Connection reuse (keep-alive)

## Why "httpc" and not "curl"

Because it is not curl. curl handles dozens of protocols, decades of edge cases,
and a threat model this does not have. This is the first mile of that road.
