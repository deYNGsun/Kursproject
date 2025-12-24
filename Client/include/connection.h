#ifndef CONNECTION_H
#define CONNECTION_H

#include <string>
#include <vector>
#include <cstdint>
#include <memory>
#include <netinet/in.h>
#include "authenticator.h"

class Connection {
public:
    Connection();
    ~Connection();

    void connect(const std::string& address, uint16_t port);
    bool authenticate(const std::string& login, const std::string& password);
    
    // Отправляет векторы и получает результаты (каждый результат после каждого вектора)
     std::vector<int32_t> sendVectors(const std::vector<std::vector<int32_t>>& vectors);
    
    void disconnect();

private:
    int socketFd = -1;
    std::unique_ptr<sockaddr_in> serverAddr;
    SHA1Authenticator authenticator;

    void sendData(const void* data, size_t size);
    void receiveData(void* buffer, size_t size);
    void setupTimeout();
};

#endif // CONNECTION_H
