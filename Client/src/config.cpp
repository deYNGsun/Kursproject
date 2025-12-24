#include "config.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <boost/program_options.hpp>

namespace po = boost::program_options;

Config::Config() {
    // Значения по умолчанию
    serverPort = 33333;
    authFile = "vclient.conf";
}

bool Config::parseArguments(int argc, char* argv[]) {
    try {
        po::options_description desc("Допустимые параметры");
        desc.add_options()
            ("help,h", "Показать справку")
            ("address,a", po::value<std::string>(&serverAddress)->required(), 
             "Сетевой адрес сервера (обязательный)")
            ("port,p", po::value<uint16_t>(&serverPort)->default_value(33333), 
             "Порт сервера (по умолчанию: 33333)")
            ("input,i", po::value<std::string>(&inputFile)->required(), 
             "Имя файла с исходными данными (обязательный)")
            ("output,o", po::value<std::string>(&outputFile)->required(), 
             "Имя файла для сохранения результатов (обязательный)")
            ("auth,c", po::value<std::string>(&authFile)->default_value("vclient.conf"), 
             "Файл с логином и паролем (по умолчанию: vclient.conf)");
        
        po::variables_map vm;
        po::store(po::parse_command_line(argc, argv, desc), vm);
        
        if (vm.count("help") || argc == 1) {
            printHelp();
            desc.print(std::cout);
            return false;
        }
        
        po::notify(vm);
        loadFromFile(authFile);
        
        if (!validate()) {
            throw std::runtime_error("Ошибка валидации параметров");
        }
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка разбора параметров: " << e.what() << std::endl;
        printHelp();
        throw;
    }
}

void Config::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл конфигурации: " + path);
    }
    
    std::string line;
    while (std::getline(file, line)) {
        size_t pos = line.find(':');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            
            if (key == "login") {
                login = value;
            } else if (key == "password") {
                password = value;
            }
        }
    }
    
    file.close();
}

bool Config::validate() const {
    if (serverAddress.empty()) {
        std::cerr << "Ошибка: адрес сервера не указан" << std::endl;
        return false;
    }
    if (inputFile.empty()) {
        std::cerr << "Ошибка: входной файл не указан" << std::endl;
        return false;
    }
    if (outputFile.empty()) {
        std::cerr << "Ошибка: выходной файл не указан" << std::endl;
        return false;
    }
    if (login.empty() || password.empty()) {
        std::cerr << "Ошибка: логин или пароль не найдены" << std::endl;
        return false;
    }
    return true;
}

void Config::printHelp() {
    std::cout << "Использование: client [параметры]\n"
              << "Клиент для передачи векторов на сервер для обработки\n\n";
}
