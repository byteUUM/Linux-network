.PHONY:all
all:server client
server:TcpServer.cc
	g++ -o $@ $^ -std=c++17 -lpthread -ljsoncpp
client:TcpClient.cc
	g++ -o $@ $^ -std=c++17 -lpthread -ljsoncpp
.PHONY:clean
clean:
	rm -rf server client