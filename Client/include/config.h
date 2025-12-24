#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <map>
#include <memory>

class Config {
public:
    Config();

    bool parseArguments(int argc, char* argv[]);
    void loadFromFile(const std::string& path);
    bool validate() const;

    // Геттеры (имена полей исправлены)
    const std::string& getOutputFile() const { return outputFile; }
    const std::string& getInputFile() const { return inputFile; }
    const std::string& getAddress() const { return serverAddress; }  // исправлено
    uint16_t getPort() const { return serverPort; }  // исправлено
    const std::string& getLogin() const { return login; }
    const std::string& getPassword() const { return password; }

    static void printHelp();

private:
    std::string serverAddress;  // это поле
    uint16_t serverPort = 33333;  // это поле
    std::string inputFile;
    std::string outputFile;
    std::string authFile = "vclient.conf";
    std::string login;
    std::string password;
};

#endif // CONFIG_H
