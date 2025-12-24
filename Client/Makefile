CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I./include
LIBS = -lboost_program_options -lcrypto++ -lpthread

# Файлы
SOURCES = main.cpp \
          src/client.cpp \
          src/config.cpp \
          src/connection.cpp \
          src/authenticator.cpp \
          src/file_handler.cpp

OBJECTS = $(SOURCES:.cpp=.o)
TARGET = client

# Основная цель
all: $(TARGET)

# Сборка исполняемого файла
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

# Автоматическое правило для компиляции .cpp файлов
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка
clean:
	rm -f $(TARGET) $(OBJECTS)

# Пересборка
rebuild: clean all

# Помощь
help:
	@echo "Использование:"
	@echo "  make      - Собрать программу"
	@echo "  make clean - Удалить скомпилированные файлы"
	@echo "  make rebuild - Пересобрать программу"
	@echo "  make help - Показать эту справку"

.PHONY: all clean rebuild help
