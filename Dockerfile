FROM gcc:12.2.0

# Установка зависимостей
RUN apt-get update && apt-get install -y \
    doxygen \
    graphviz \
    && rm -rf /var/lib/apt/lists/*

# Рабочая директория
WORKDIR /app

# Копирование исходников
COPY . .
COPY Doxyfile ./

# Сборка приложений
RUN make all

# Генерация документации
RUN doxygen Doxyfile

# Точка входа (запуск тестов по умолчанию)
CMD ["./test_app"]
