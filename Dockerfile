# syntax=docker/dockerfile:1

# Этап сборки: здесь ставлю все инструменты и собираю проект в чистом Linux.
FROM ubuntu:24.04 AS builder
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    ninja-build \
    git \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . /src

# Сборка идёт с тестами, чтобы сразу проверить проект внутри контейнера.
RUN cmake -S /src -B /build -G Ninja -DBUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Release \
    && cmake --build /build -j$(nproc)

# Финальный образ: оставляю только готовые бинарники, без временных файлов сборки.
FROM ubuntu:24.04 AS runtime
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    libstdc++6 \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Копирую основную программу и два режима для проверки: тесты и сценарий.
COPY --from=builder /build/target_exec /usr/local/bin/target_exec
COPY --from=builder /build/tests/tests_runner /usr/local/bin/tests_runner
COPY --from=builder /build/tests/scenario_runner /usr/local/bin/scenario_runner

# Входная точка сама выбирает режим: app, test или scenario.
COPY docker/entrypoint.sh /usr/local/bin/sortviz

RUN chmod +x /usr/local/bin/sortviz

ENTRYPOINT ["/usr/local/bin/sortviz"]
# По умолчанию показываю справку основной программы, если режим не указан.
CMD ["app", "--help"]
