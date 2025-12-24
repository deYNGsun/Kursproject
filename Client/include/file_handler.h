#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <vector>
#include <string>
#include <cstdint>

using VectorData = std::vector<int32_t>;

class FileHandler {
public:
    static std::vector<VectorData> readBinaryFile(const std::string& path);
    static void writeTextFile(const std::string& path, const std::vector<int32_t>& results);
    
private:
    static void checkFileOpen(const std::ifstream& file, const std::string& path);
    static void checkFileOpen(const std::ofstream& file, const std::string& path);
};

#endif // FILE_HANDLER_H
