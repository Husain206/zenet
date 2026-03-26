CXX = g++
CFLAGS = -Wall -Wextra -Wpedantic -g

ser_win  := ./src/*.cpp -lws2_32
cli_win  := ./src/*.cpp -lws2_32

ser_unix := ./src/server.cpp ./src/zenet.cpp 
cli_unix := ./src/client.cpp ./src/zenet.cpp


server_win: 
	$(CXX) $(CFLAGS) $(ser_win) -o server.exe

client_win: 
	$(CXX) $(CFLAGS) $(cli_win) -o client.exe

server_unix: 
	$(CXX) $(CFLAGS) $(ser_unix) -o server 

client_unix: 
	$(CXX) $(CFLAGS) $(cli_unix) -o client

clean:
	rm -rf server client
	@echo "cleaned"

help:
	@echo "Usage:"
	@echo "  make server_win  - build win server"
	@echo "  make client_win  - Build win client"
	@echo "  make server_unix - build unix server"
	@echo "  make client_unix - build unix client"
	@echo "  make clean       - clean binaries"
