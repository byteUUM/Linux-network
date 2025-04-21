.PHONY:all
all:sv ct
sv:TcpServer.cc
	g++ -o $@ $^ -std=c++17 -lpthread -ljsoncpp
ct:TcpClient.cc
	g++ -o $@ $^ -std=c++17 -lpthread -ljsoncpp
.PHONY:clean
clean:
	rm -rf sv ct