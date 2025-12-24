#include "file_handler.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

std::vector<VectorData> FileHandler::readBinaryFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    checkFileOpen(file, path);
    
    // Объявляем локальную переменную vectors
    std::vector<VectorData> vectors;
    
    try {
        // Чтение количества векторов
        int32_t numVectors;
        file.read(reinterpret_cast<char*>(&numVectors), sizeof(numVectors));
        
        if (!file) {
            throw std::runtime_error("Ошибка чтения количества векторов");
        }
        
        std::cout << "DEBUG: Количество векторов в файле: " << numVectors << std::endl;
        vectors.reserve(numVectors);
        
        // Чтение каждого вектора
        for (int32_t i = 0; i < numVectors; ++i) {
            // Чтение размера вектора
            int32_t vectorSize;
            file.read(reinterpret_cast<char*>(&vectorSize), sizeof(vectorSize));
            
            if (!file || vectorSize < 0) {
                throw std::runtime_error("Ошибка чтения размера вектора " + std::to_string(i));
            }
            
            std::cout << "DEBUG: Вектор " << i << ", размер: " << vectorSize << std::endl;
            
            // Чтение данных вектора
            VectorData vectorData(vectorSize);
            file.read(reinterpret_cast<char*>(vectorData.data()), 
                     vectorSize * sizeof(int32_t));
            
            if (!file) {
                throw std::runtime_error("Ошибка чтения данных вектора " + std::to_string(i));
            }
            
            vectors.push_back(std::move(vectorData));
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при чтении файла " << path << ": " << e.what() << std::endl;
        throw;
    }
    
    file.close();
    std::cout << "DEBUG: Успешно прочитано " << vectors.size() << " векторов" << std::endl;
    return vectors;
}

void FileHandler::writeTextFile(const std::string& path, 
                               const std::vector<int32_t>& results) {
    std::cout << "DEBUG: Начало записи в файл: " << path << std::endl;
    std::cout << "DEBUG: Количество результатов: " << results.size() << std::endl;
    
    std::ofstream file(path);
    checkFileOpen(file, path);
    
    try {
        // Запись количества результатов
        file << results.size();
        std::cout << "DEBUG: Записано количество: " << results.size() << std::endl;
        
        // Запись самих результатов через пробел
        for (size_t i = 0; i < results.size(); ++i) {
            file << " " << results[i];
            std::cout << "DEBUG: Записан результат " << i << ": " << results[i] << std::endl;
        }
        
        file << std::endl;
        
        // Проверка состояния файла
        if (!file.good()) {
            std::cerr << "DEBUG: Ошибка состояния файла после записи!" << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка при записи файла " << path << ": " << e.what() << std::endl;
        throw;
    }
    
    file.close();
    std::cout << "DEBUG: Файл успешно закрыт" << std::endl;
}

void FileHandler::checkFileOpen(const std::ifstream& file, const std::string& path) {
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для чтения: " + path);
    }
}

void FileHandler::checkFileOpen(const std::ofstream& file, const std::string& path) {
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для записи: " + path);
    }
}
