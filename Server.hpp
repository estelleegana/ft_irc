#pragma once

#include <iostream>//exception cerr
#include <cstdlib>//atoi
#include <sys/socket.h>//socket
#include <arpa/inet.h>//htons
#include <vector>
#include <sys/poll.h>


#define RED "\033[31m"
#define GREEN "\033[32m"
#define bold "\033[1m"
#define RESET "\033[0m"

class Server
{
	private:
		int _port;
		std::string _password;
		int _server_fd;
		std::vector<pollfd> _fds;
	public:
		Server(int &port, std::string &password);
		~Server();

		bool parse_port();
		bool parse_password();
		void init();//creer socket server
		void run();//boucle ac poll()
};

//