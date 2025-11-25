#include "Channel.hpp"
#include "Client.hpp"
#include "Commands.hpp"
#include "Server.hpp"

int main(int argc, char **argv)
{
	(void)argv;
	if (argc != 3)
	{
		std::cerr << "Usage: ./ircserv <port> <password>" << std::endl;
		return 1;
	}
	
	try
	{
		int port = atoi(argv[1]);
		std::string password = argv[2];
		Server server(port, password);
		server.init();
		server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return 1;
	}
	return 0;
}