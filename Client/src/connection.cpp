#include "connection.h"
#include <iostream>
#include <stdexcept>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

Connection::Connection() : serverAddr(std::make_unique<sockaddr_in>()) {
    // Конструктор
}

Connection::~Connection() {
    disconnect();
}

void Connection::connect(const std::string& address, uint16_t port) {
    try {
        // Создание сокета
        socketFd = socket(AF_INET, SOCK_STREAM, 0);
        if (socketFd == -1) {
            throw std::system_error(errno, std::generic_category(), 
                                   "Ошибка создания сокета");
        }
        
        // Настройка таймаута
        setupTimeout();
        
        // Заполнение адресной структуры
        memset(serverAddr.get(), 0, sizeof(sockaddr_in));
        serverAddr->sin_family = AF_INET;
        serverAddr->sin_port = htons(port);
        
        if (inet_pton(AF_INET, address.c_str(), &serverAddr->sin_addr) <= 0) {
            throw std::runtime_error("Неверный адрес сервера: " + address);
        }
        
        // Установка соединения
        if (::connect(socketFd, reinterpret_cast<sockaddr*>(serverAddr.get()), 
                     sizeof(sockaddr_in)) == -1) {
            throw std::system_error(errno, std::generic_category(), 
                                   "Ошибка подключения к серверу");
        }
        
        std::cout << "Подключено к серверу " << address << ":" << port << std::endl;
        
    } catch (const std::exception& e) {
        if (socketFd != -1) {
            close(socketFd);
            socketFd = -1;
        }
        throw;
    }
}

bool Connection::authenticate(const std::string& login, const std::string& password) {
    try {
        // Генерация соли и вычисление хэша
        std::string salt = authenticator.generateSalt();
        std::string hash = authenticator.computeHash(salt, password);
        
        // Формирование сообщения аутентификации
        std::string authMessage = login + salt + hash;
        
        // Отправка сообщения аутентификации
        sendData(authMessage.c_str(), authMessage.length());
        
        // Получение ответа от сервера
        char response[4] = {0};
        receiveData(response, 2); // Читаем 3 байта: "OK" + нулевой байт
        
        if (strcmp(response, "OK") == 0) {
            std::cout << "Аутентификация успешна" << std::endl;
            return true;
        } else {
            std::cout << "Аутентификация не удалась" << std::endl;
            return false;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка аутентификации: " << e.what() << std::endl;
        throw;
    }
}

std::vector<int32_t> Connection::sendVectors(const std::vector<std::vector<int32_t>>& vectors) {
    try {
        std::vector<int32_t> results;
        results.reserve(vectors.size());
        
        // Отправка количества векторов
        int32_t numVectors = static_cast<int32_t>(vectors.size());
        std::cout << "Отправка количества векторов: " << numVectors << std::endl;
        sendData(&numVectors, sizeof(numVectors));
        
        // Отправка каждого вектора и получение результата
        for (size_t i = 0; i < vectors.size(); ++i) {
            const auto& vectorData = vectors[i];
            
            // Отправка размера вектора
            int32_t vectorSize = static_cast<int32_t>(vectorData.size());
            std::cout << "Вектор " << i << ", размер: " << vectorSize << std::endl;
            sendData(&vectorSize, sizeof(vectorSize));
            
            // Отправка данных вектора
            if (!vectorData.empty()) {
                sendData(vectorData.data(), vectorSize * sizeof(int32_t));
            }
            
            // Получение результата для этого вектора (сумма элементов)
            int32_t vectorResult;
            receiveData(&vectorResult, sizeof(vectorResult));
            std::cout << "Получен результат для вектора " << i << ": " << vectorResult << std::endl;
            results.push_back(vectorResult);
        }
        
        std::cout << "Всего получено результатов: " << results.size() << std::endl;
        return results;
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка отправки векторов или получения результатов: " << e.what() << std::endl;
        throw;
    }
}

void Connection::disconnect() {
    if (socketFd != -1) {
        close(socketFd);
        socketFd = -1;
        std::cout << "Соединение закрыто" << std::endl;
    }
}

void Connection::sendData(const void* data, size_t size) {
    ssize_t sent = 0;
    const char* buffer = static_cast<const char*>(data);
    
    while (sent < static_cast<ssize_t>(size)) {
        ssize_t result = send(socketFd, buffer + sent, size - sent, 0);
        if (result == -1) {
            throw std::system_error(errno, std::generic_category(), 
                                   "Ошибка отправки данных");
        }
        sent += result;
    }
}

void Connection::receiveData(void* buffer, size_t size) {
    ssize_t received = 0;
    char* buf = static_cast<char*>(buffer);
    
    while (received < static_cast<ssize_t>(size)) {
        ssize_t result = recv(socketFd, buf + received, size - received, 0);
        if (result == -1) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                throw std::runtime_error("Таймаут при ожидании данных от сервера");
            }
            throw std::system_error(errno, std::generic_category(), 
                                   "Ошибка приема данных");
        } else if (result == 0) {
            throw std::runtime_error("Соединение закрыто сервером");
        }
        received += result;
    }
}

void Connection::setupTimeout() {
    struct timeval timeout;
    timeout.tv_sec = 180;  // 3 минуты
    timeout.tv_usec = 0;
    
    if (setsockopt(socketFd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        throw std::system_error(errno, std::generic_category(), 
                               "Ошибка установки таймаута");
    }
}
