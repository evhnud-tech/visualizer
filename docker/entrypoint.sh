#!/bin/sh
set -eu

mode="${1:-app}"

case "$mode" in
  test)
    shift || true
    exec /usr/local/bin/tests_runner "$@"
    ;;
  scenario)
    shift || true
    exec /usr/local/bin/scenario_runner "$@"
    ;;
  app)
    shift || true
    exec /usr/local/bin/target_exec "$@"
    ;;
  --help|-h|help)
    cat <<'EOF'
Usage:
  docker run --rm sortviz test
  docker run --rm sortviz scenario [--export FILE]
  docker run --rm sortviz app [app-args]

App arguments:
  --help            показать справку
  --all             запустить все алгоритмы
  --algorithm NAME  выбрать один алгоритм
  --file PATH       загрузить массив из файла
  --delay MS        задержка между шагами
  --export FILE     сохранить статистику в CSV
EOF
    ;;
  *)
    exec /usr/local/bin/target_exec "$@"
    ;;
esac