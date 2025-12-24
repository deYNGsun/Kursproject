set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск зависимостей
find_package(Boost 1.66.0 REQUIRED COMPONENTS program_options)
find_package(CryptoPP REQUIRED)

# Исходные файлы
set(SOURCES
    main.cpp
    src/client.cpp
    src/config.cpp
    src/connection.cpp
    src/authenticator.cpp
    src/file_handler.cpp
)

# Заголовочные файлы
set(HEADERS
    include/client.h
    include/config.h
    include/connection.h
    include/authenticator.h
    include/file_handler.h
)

# Создание исполняемого файла
add_executable(client ${SOURCES} ${HEADERS})

# Подключение зависимостей
target_include_directories(client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(client PRIVATE 
    Boost::program_options
    CryptoPP::cryptopp
    pthread
)

# Настройка компилятора
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(client PRIVATE -Wall -Wextra -Werror)
endif()

# Установка
install(TARGETS client DESTINATION bin)
