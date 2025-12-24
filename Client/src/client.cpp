#include "client.h"
#include <iostream>
#include <chrono>

Client::Client() {
    config = std::make_unique<Config>();
    connection = std::make_unique<Connection>();
    fileHandler = std::make_unique<FileHandler>();
}

int Client::run(int argc, char* argv[]) {
    try {
        // Разбор аргументов командной строки
        if (!config->parseArguments(argc, argv)) {
            return 0; // Вывод справки
        }
        
        // Выполнение вычислений
        executeCalculation();
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << std::endl;
        return 1;
    }
}

void Client::executeCalculation() {
    try {
        if (!config || !connection) {
            throw std::runtime_error("Конфигурация или соединение не инициализированы");
        }
        
        // 1. Чтение векторов из файла (FileHandler::readBinaryFile - статический метод)
        std::cout << "Чтение данных из файла: " << config->getInputFile() << std::endl;
        auto vectors = FileHandler::readBinaryFile(config->getInputFile());
        std::cout << "Прочитано векторов: " << vectors.size() << std::endl;
        
        // 2. Подключение к серверу
        std::cout << "Подключение к серверу..." << std::endl;
        connection->connect(config->getAddress(), config->getPort());
        
        // 3. Аутентификация
        std::cout << "Аутентификация..." << std::endl;
        if (!connection->authenticate(config->getLogin(), config->getPassword())) {
            throw std::runtime_error("Ошибка аутентификации");
        }
        
        // 4. Отправка векторов и получение результатов
        std::cout << "Отправка данных на сервер..." << std::endl;
        auto results = connection->sendVectors(vectors);  // <-- объявляем results
        std::cout << "Получено результатов: " << results.size() << std::endl;
        
        // 5. Отладочный вывод результатов
        std::cout << "DEBUG: Получены результаты:" << std::endl;
        for (size_t i = 0; i < results.size(); ++i) {  // <-- исправлено size_t i
            std::cout << "  [" << i << "] = " << results[i] << std::endl;
        }
        
        // 6. Сохранение результатов (используем геттер)
        std::cout << "DEBUG: Сохранение в файл: " << config->getOutputFile() << std::endl;
        FileHandler::writeTextFile(config->getOutputFile(), results);
        
        std::cout << "Результаты сохранены в файл: " << config->getOutputFile() << std::endl;
        
        // 7. Закрытие соединения
        connection->disconnect();
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при выполнении расчета: " << e.what() << std::endl;
        throw;
    }
}
