# Integral System

Клиент-серверная система распределённого численного интегрирования **1/ln(x)**.

## Технологии
| Библиотека | Назначение |
|---|---|
| Asio (standalone) | TCP-сеть |
| cereal | Бинарная сериализация |
| spdlog | Логирование |
| GoogleTest | Unit-тесты |

## Сборка  

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

## Запуск (локально)

**Терминал 1 — сервер:**
```bash
./build/server/integral_server
```
Введите: `a`, `b`, `step`, метод, кол-во клиентов, порт.

**Терминал 2, 3... — клиенты:**
```bash
./build/client/integral_client 127.0.0.1 9000
```

## Тесты
```bash
cd build && ctest --output-on-failure
```

## Docker
```bash
docker-compose up --build
```

## Методы интегрирования
| ID | Метод |
|----|-------|
| 0  | Левые прямоугольники |
| 1  | Правые прямоугольники |
| 2  | Трапеции |
| 3  | Симпсон |
