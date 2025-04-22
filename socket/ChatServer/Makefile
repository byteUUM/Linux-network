.PHONY:all
all:client server
client:UdpClient.cc
	g++ -o $@ $^ -std=c++17 -lpthread
server:UdpServer.cc
	g++ -o $@ $^ -std=c++17 -lpthread
.PHONY:clean
clean:
	rm -rf server client
