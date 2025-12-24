#include "authenticator.h"
#include <cryptopp/filters.h>
#include <iomanip>
#include <sstream>

SHA1Authenticator::SHA1Authenticator() {
    // Конструктор
}

std::string SHA1Authenticator::generateSalt() {
    // Генерация 64 бит (8 байт) случайных данных
    unsigned char saltBytes[8];
    rng.GenerateBlock(saltBytes, sizeof(saltBytes));
    
    // Преобразование в шестнадцатеричную строку
    std::string hexSalt = toHexString(saltBytes, sizeof(saltBytes));
    
    // Дополнение до 16 символов нулями слева
    return padLeft(hexSalt, 16, '0');
}

std::string SHA1Authenticator::computeHash(const std::string& salt, 
                                           const std::string& password) {
    // Конкатенация соли и пароля
    std::string data = salt + password;
    
    // Вычисление SHA-1 хэша
    CryptoPP::SHA1 hash;
    std::string digest;
    
    CryptoPP::StringSource ss(data, true,
        new CryptoPP::HashFilter(hash,
            new CryptoPP::HexEncoder(
                new CryptoPP::StringSink(digest)
            )
        )
    );
    
    return digest;
}

std::string SHA1Authenticator::toHexString(const unsigned char* data, size_t length) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    
    for (size_t i = 0; i < length; ++i) {
        ss << std::setw(2) << static_cast<unsigned>(data[i]);
    }
    
    return ss.str();
}

std::string SHA1Authenticator::padLeft(const std::string& str, size_t length, char padChar) {
    if (str.length() >= length) {
        return str;
    }
    
    return std::string(length - str.length(), padChar) + str;
}