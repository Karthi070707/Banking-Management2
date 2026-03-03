FROM ubuntu:22.04

RUN apt-get update && \
    apt-get install -y build-essential cmake

WORKDIR /app

COPY . .

RUN mkdir build
WORKDIR /app/build

RUN cmake ..
RUN cmake --build .

CMD ["./BankingSystem"]