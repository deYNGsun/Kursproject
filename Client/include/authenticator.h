#ifndef AUTHENTICATOR_H
#define AUTHENTICATOR_H

#include <string>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/osrng.h>

class SHA1Authenticator {
public:
    SHA1Authenticator();
    
    std::string generateSalt();
    std::string computeHash(const std::string& salt, const std::string& password);
    
private:
    CryptoPP::AutoSeededRandomPool rng;
    
    std::string toHexString(const unsigned char* data, size_t length);
    std::string padLeft(const std::string& str, size_t length, char padChar);
};

#endif // AUTHENTICATOR_H