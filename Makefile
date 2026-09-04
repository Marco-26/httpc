CC      := cc
CFLAGS  := -Wall -Wextra -std=c11 -g
LDFLAGS :=
TARGET  := httpc

SRCS := main.c utils.c url/url.c dns/dns.c conn/conn.c http/http.c
OBJS := $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

sanitize: CFLAGS += -fsanitize=address,undefined
sanitize: clean $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean sanitize
