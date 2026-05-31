# PKS — Визуализатор алгоритмов сортировки

Проект на **C++17** для визуализации работы классических алгоритмов сортировки (Bubble Sort, Selection Sort, Insertion Sort) в консоли. Поддерживает пользовательские массивы и подключение пользовательских алгоритмов.

---

## Структура проекта

```
pks_project/
├─ src/                 # исходники проекта
├─ include/             # заголовочные файлы
├─ tests/               # unit-тесты и сценарии
├─ CMakeLists.txt       # файл сборки CMake
└─ README.md
```

---
## Реализованные модули

- `Application` — координирует работу приложения;
- `ISortAlgorithm` — общий интерфейс алгоритмов сортировки;
- `BubbleSort`, `QuickSort`, `MergeSort` — конкретные алгоритмы;
- `SortAlgorithmFactory` — создаёт нужный алгоритм по имени;
- `DataGenerator` — генерирует массивы разных типов;
- `ConsoleVisualizer` — выводит шаги сортировки в консоль;
- `SortStep`, `SortStatistics` — структуры данных для шагов и статистики.

## Требования

* C++17 совместимый компилятор (`g++` MinGW или MSVC)
* CMake 3.10+
* Windows (PowerShell) или Linux/macOS
* GoogleTest (встроено через CMake)

---
## Сборка проекта (Docker)
```powershell
docker build -t pks-sorting-visualizer .
```

## Сборка проекта

1. Создать отдельную папку для сборки и перейти в неё:

```powershell
cd D:\vyz\pks_project
mkdir build
cd build
```

2. Сгенерировать Makefile для MinGW:

```powershell
cmake .. -G "MinGW Makefiles"
```

3. Собрать проект:

```powershell
cmake --build .
```

После сборки появятся исполняемые файлы:

* `sorting_visualizer.exe` — основная программа
* `unit_tests.exe` — unit-тесты
* `scenario_auto_bubble.exe` — сценарий с автоматической сортировкой пузырьком
* `scenario_custom_array_insertion.exe` — сценарий с пользовательским массивом и сортировкой вставками
* `scenario_registry_custom_algorithm.exe` — сценарий с пользовательским алгоритмом через реестр

---
## Запуск программы (Docker)

### Основной визуализатор:

```powershell
docker run -it --rm pks-sorting-visualizer
```

* Выбор алгоритма сортировки
* Установка размера массива и скорости анимации
* Запуск сортировки и наблюдение за визуализацией в консоли
* Выход


---

### Unit-тесты:

```powershell
docker build --target builder -t pks-builder .
docker run -it --rm pks-builder ./unit_tests
```

* Проверка корректности всех классов и функций
* Результаты выводятся в консоль и могут быть сохранены в `TEST_RESULTS.txt`

---
## Запуск программы

### Основной визуализатор:

```powershell
.\sorting_visualizer.exe
```

* Выбор алгоритма сортировки
* Установка размера массива и скорости анимации
* Запуск сортировки и наблюдение за визуализацией в консоли
* Выход

---

### Unit-тесты:

```powershell
.\unit_tests.exe
```

* Проверка корректности всех классов и функций
* Результаты выводятся в консоль и могут быть сохранены в `TEST_RESULTS.txt`

---

### Сценарии:

1. Автоматическая сортировка пузырьком:

```powershell
.\scenario_auto_bubble.exe
```

2. Пользовательский массив с сортировкой вставками:

```powershell
.\scenario_custom_array_insertion.exe
```

3. Пользовательский алгоритм через реестр:

```powershell
.\scenario_registry_custom_algorithm.exe
```

* Результаты сценариев сохраняются в `SCENARIO_RESULTS.txt`

---

## Добавление пользовательского алгоритма

1. Создайте новый класс для алгоритма, например `MySort.cpp` / `MySort.h` в папке `src`:

```cpp
class MySort : public ISortAlgorithm {
public:
    std::string getName() const override { return "My Custom Sort"; }
    void sort(std::vector<int>& array, IObserver* observer) override {
        // здесь ваша реализация сортировки
    }
};
```

2. Зарегистрируйте алгоритм в реестре в папке `include/pks`:

```cpp
AlgorithmRegistry registry;
registry.registerAlgorithm(std::make_shared<MySort>());
```

3. После этого алгоритм появится в меню выбора алгоритма в `sorting_visualizer.exe` и его можно запускать на любом массиве, включая пользовательский.

## Советы по использованию

1. Сначала запускайте `unit_tests.exe`, чтобы убедиться в корректности всех функций.
2. Далее используйте `sorting_visualizer.exe` для интерактивной визуализации.
3. Для автоматических проверок запускайте сценарии.

## Пример сценария работы

1. Выбрать алгоритм сортировки.
2. Выбрать тип входных данных.
3. Указать размер массива.
4. Получить пошаговую визуализацию сортировки и статистику.