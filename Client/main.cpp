#include "client.h"
#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[]) {
    try {
        Client client;
        return client.run(argc, argv);
        
    } catch (const std::exception& e) {
        std::cerr << "Фатальная ошибка: " << e.what() << std::endl;
        std::cerr << "Программа завершена аварийно" << std::endl;
        return EXIT_FAILURE;
    }
}