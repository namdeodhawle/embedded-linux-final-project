CC ?= gcc
CFLAGS ?= -O2 -g
WARN := -std=c11 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS += -Iinclude
BIN := out
.PHONY: all test clean
all: $(BIN)/health-server $(BIN)/health-client
$(BIN):
	mkdir -p $@
$(BIN)/health-server: src/server.c src/monitor.c include/monitor.h | $(BIN)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) src/server.c src/monitor.c $(LDFLAGS) -pthread $(LDLIBS) -o $@
$(BIN)/health-client: client/client.c | $(BIN)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) client/client.c $(LDFLAGS) $(LDLIBS) -o $@
$(BIN)/test-monitor: tests/test_monitor.c src/monitor.c include/monitor.h | $(BIN)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) tests/test_monitor.c src/monitor.c $(LDFLAGS) $(LDLIBS) -o $@
test: all $(BIN)/test-monitor
	./$(BIN)/test-monitor
	python3 tests/test_integration.py
clean:
	rm -rf $(BIN)
