#include "Server.hpp"

Server::Server(int &port, std::string &password) : _port(port), _password(password)
{
	if (parse_port() && parse_password())
		init();
}

Server::~Server() {}

bool Server::parse_port()
{
	if (_port == 6667)
		return 1;
	return 0;
}

bool Server::parse_password()
{
	if (_password == "motdepasse")
		return 1;
	return 0;
}

//initialise le serveur...
void Server::init()
{
	//creer le serveur
	_server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (_server_fd < 0)
		throw std::runtime_error(RED"Erreur socket()"RESET);

	//le REUSEADDR permet de reutiliser ce port direct en cas de Ctrl+C
	int opt = 1;//1 = ON, 0 = OFF
	if (setsockopt(_server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
		throw std::runtime_error(RED"Erreur setsockopt()"RESET);

	//bind
	struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(_server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0)
		throw std::runtime_error(RED"Erreur bind()"RESET);
	// bind(_server_fd, (struct sockaddr*)&addr, sizeof(addr));

	//ecouter le port et attendre des potentielles connexions des utilisateurs
	if (listen(_server_fd, SOMAXCONN) < 0)
		throw std::runtime_error(RED"Erreur listen()"RESET);

	//ajouter le serveur a poll
	pollfd server_poll;
	server_poll.fd = _server_fd;
	server_poll.events = POLLIN;
	_fds.push_back(server_poll);
}

//puis ecoute
void Server::run()
{
	//poll : surveille un fd et dit ce qui a ete pris du fd (commande, msg, deconnexion..)
}