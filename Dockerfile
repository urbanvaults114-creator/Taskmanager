
FROM gcc:14

WORKDIR /app

COPY . .

RUN mkdir -p database

RUN g++ -std=c++17 -pthread \
    -Ibackend/include \
    backend/src/TaskList.cpp \
    backend/src/main.cpp \
    -o taskmanager

EXPOSE 3000

CMD ["./taskmanager"]
