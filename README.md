<div align="center">

# ⚙️ Системы реального времени

### Лабораторные работы

**Захар Копейка**

`C++20` · `CMake` · `Ninja` · `Windows 11`

</div>

---

Здесь собраны восемь самостоятельных проектов по курсу «Системы реального времени». В каждой папке находятся исходный код, файл сборки, отчёт и снимки проверки программы.

## Содержание

| Работа | Тема | Материалы | Результат |
|---|---|---|---|
| **01** | **Утренняя зарядка** — исходный цикл, факториал, сравнение обычного и параллельного запуска | [Проект](Lab1) · [Отчёт](Lab1/Отчёт.docx) | [Снимок](Lab1/screenshots/original.png) |
| **02** | **What's going on** — работа трёх потоков и синхронизация вывода мьютексом | [Код](Lab2/main.cpp) · [Отчёт](Lab2/Отчёт.docx) | [Снимок](Lab2/screenshots/release.png) |
| **03** | **100 и 1 монета** — распределение монет между потоками с использованием `std::mutex` | [Код](Lab3/main.cpp) · [Отчёт](Lab3/Отчёт.docx) | [Снимок](Lab3/screenshots/run.png) |
| **04** | **Три толстяка** — синхронизация нескольких потоков и проверка трёх сценариев | [Код](Lab4/main.cpp) · [Отчёт](Lab4/Отчёт.docx) | [Снимок](Lab4/screenshots/run.png) |
| **05** | **Самодельный мьютекс** — реализация `SpinMutex` на атомарной переменной | [Код](Lab5/main.cpp) · [Отчёт](Lab5/Отчёт.docx) | [Снимок](Lab5/screenshots/run.png) |
| **06** | **Корутины** — пример C++20 и собственный вариант прогресс-бара | [Код](Lab6/main.cpp) · [Отчёт](Lab6/Отчёт.docx) | [Снимок](Lab6/screenshots/run.png) |
| **07** | **UDP и TCP сокеты** — локальные серверы и клиенты для двух протоколов | [Проект](Lab7) · [Отчёт](Lab7/Отчёт.docx) | [UDP](Lab7/screenshots/udp.png) · [TCP](Lab7/screenshots/tcp.png) |
| **X** | **Версионный lock-free стек** — хранение точек параболы и проверка снимков читателями | [Код](LabX/main.cpp) · [Отчёт](LabX/Отчёт.docx) | [Снимок](LabX/screenshots/run.png) |

## Сборка и запуск

Для сборки нужны **CMake 3.20+**, **Ninja** и компилятор **GCC с поддержкой C++20**. Команды ниже приведены для PowerShell.

Пример для первой работы:

```powershell
cmake -S Lab1 -B Lab1/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build Lab1/build
.\Lab1\build\factorial.exe
.\Lab1\build\threads.exe
```

Для программы потоков введите `0` для обоих вариантов, `1` для последовательного или `2` для параллельного запуска. Программа выводит время по `clock()` и `steady_clock`; медианы пяти запусков каждого режима записаны в [журнале ЛР1](Lab1/screenshots/whole-process.log.txt).

Безопасный вариант цикла из п. 1.1 можно запустить командой `.\Lab1\build\original_fixed.exe`.

Файл `original.cpp` содержит исходный цикл из пункта 1.1 без исправления. После вывода цифр он обращается за границы строки, поэтому `original.exe` может завершиться аварийно.

Пункт 1.2 дополнительно проверен в **Visual Studio 2022 Build Tools (MSVC)**. Команды для повторения этой проверки:

```powershell
cmake -S Lab1 -B Lab1/build-msvc -G "Visual Studio 17 2022" -A x64
cmake --build Lab1/build-msvc --config Debug
cmake --build Lab1/build-msvc --config Release
.\Lab1\build-msvc\Debug\factorial.exe
.\Lab1\build-msvc\Release\factorial.exe
```

Для остальных работ достаточно заменить `Lab1` на нужную папку. Во второй работе `main.exe` выводит результат с мьютексом, а отдельная программа без переменной `m` запускается так:

```powershell
.\Lab2\build\no_mutex.exe
```

Седьмая работа собирается тем же способом, но создаёт четыре программы:

```text
udp_server.exe    udp_client.exe
tcp_server.exe    tcp_client.exe
```

Сервер и клиент запускаются в отдельных окнах терминала.

### ЛРX

Из корня репозитория в PowerShell:

```powershell
cmake -S LabX -B LabX/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build LabX/build
.\LabX\build\main.exe
```

Запуск длится около пяти секунд. В конце программа выводит число опубликованных версий, счётчики четырёх читателей, ошибки консистентности и расход памяти. [Первый](LabX/screenshots/run.log.txt) и [повторный](LabX/screenshots/run_repeat.log.txt) запуски выполнены в [одной сборке Release](LabX/screenshots/builds.log.txt); различия замеров объяснены в отчёте.

## Структура проекта

```text
LabN/
├── CMakeLists.txt       # параметры сборки
├── *.cpp                # исходный код
├── Отчёт.docx           # описание и результаты
└── screenshots/         # снимки и журналы запусков
```

В `Lab1` есть исходный и исправленный циклы, факториал и сравнение потоков. В `Lab7` находятся четыре исходных файла — отдельно для UDP/TCP сервера и клиента.

---

<div align="center">
<sub>Лабораторные работы по дисциплине «Системы реального времени»</sub>
</div>
