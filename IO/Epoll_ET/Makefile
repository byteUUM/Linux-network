.PHONY:all
all:server client
server:Main.cc
	g++ -o $@ $^ -std=c++17 -lpthread -ljsoncpp -g
client:Client.cc
	g++ -o $@ $^ -std=c++17 -lpthread -ljsoncpp
.PHONY:clean
clean:
	rm -rf server client
