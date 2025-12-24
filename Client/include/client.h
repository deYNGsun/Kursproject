#ifndef CLIENT_H
#define CLIENT_H

#include <memory>
#include "config.h"
#include "connection.h"
#include "file_handler.h"

class Client {
public:
    Client();
    int run(int argc, char* argv[]);
    
private:
    std::unique_ptr<Config> config;
    std::unique_ptr<Connection> connection;
    std::unique_ptr<FileHandler> fileHandler;
    
    void executeCalculation();
};

#endif // CLIENT_H