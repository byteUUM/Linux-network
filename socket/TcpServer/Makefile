.PHONY:all
all:server client
server:TcpServer.cc
	g++ -o $@ $^ -std=c++17 -lpthread -g
client:TcpClient.cc
	g++ -o $@ $^ -std=c++17 -lpthread
.PHONY:clean
clean:
	rm -rf server client