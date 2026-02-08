# HyperLogLog Analysis

Реализация и исследование алгоритма HyperLogLog для оценки количества уникальных элементов в потоке данных.

## Структура

```
hyperloglog/
├── include/
│   ├── random_stream.h    # Генератор потока
│   ├── hash_func.h        # Хеш-функции
│   └── hyperloglog.h      # HyperLogLog и HyperLogLog++
├── src/
│   ├── random_stream.cpp
│   ├── hash_func.cpp
│   ├── hyperloglog.cpp
│   └── main.cpp           # Эксперименты
├── scripts/
│   └── visualize.py       # Графики
├── data/                  # Результаты (генерируются)
└── CMakeLists.txt
```

## Сборка

```bash
mkdir build && cd build
cmake ..
make
```

## Запуск

```bash
./hll_analysis
cd ../scripts
python3 visualize.py
```

## Зависимости

- C++17
- CMake 3.10+
- Python 3 с matplotlib и pandas (для графиков)
