.PHONY:all
all:server client
server:Server.cc
	g++ -o $@ $^ -std=c++17 -lpthread -g
client:Client.cc
	g++ -o $@ $^ -std=c++17 -lpthread
.PHONY:clean
clean:
	rm -rf server client
