# Text Processing — Coursework (C)

**Курсовая работа по программированию на языке C | Вариант 4.6**

Консольная программа для обработки текстовых данных. Проект реализует несколько операций над предложениями и словами: удаление повторяющихся предложений, подсчёт частоты слов, изменение порядка символов, фильтрацию и сортировку предложений.

Работа была выполнена в рамках учебного курса по программированию на языке C в 2025 году.

---

## Содержание

- [О проекте](#о-проекте)
- [Возможности](#возможности)
- [Режимы работы](#режимы-работы)
- [Формат ввода](#формат-ввода)
- [Сборка и запуск](#сборка-и-запуск)
- [Особенности реализации](#особенности-реализации)
- [Известные ограничения](#известные-ограничения)
- [Структура проекта](#структура-проекта)
- [English version](#english-version)

---

## О проекте

Цель работы — разработать консольное приложение для выполнения различных операций над текстом с использованием языка C.

Основное внимание в проекте уделено:

- Работе со строками и символьными массивами.
- Динамическому выделению и освобождению памяти.
- Использованию указателей и указателей на указатели.
- Работе со структурами.
- Разделению программы на функциональные блоки.
- Обработке и преобразованию текстовых данных.

Программа позволяет выбрать одну из доступных операций, ввести произвольный текст и получить результат его обработки.

## Возможности

Программа поддерживает следующие операции:

| № | Операция | Описание |
|---|---|---|
| 0 | Первичная обработка текста | Удаление повторяющихся предложений без учёта регистра символов. |
| 1 | Подсчёт повторений слов | Подсчёт количества вхождений каждого слова в тексте без учёта регистра. |
| 2 | Разворот слов | Изменение порядка символов внутри каждого слова. |
| 3 | Фильтрация предложений | Удаление предложений, содержащих запятые. |
| 4 | Сортировка предложений | Сортировка предложений по убыванию ASCII-кода определённого символа. |
| 5 | Справка | Вывод списка доступных операций. |
| 9 | Экспериментальная операция | Дополнительная обработка текста на основе поиска отношений подстрок между предложениями. |

## Режимы работы

### 0. Первичная обработка текста

Программа разбивает введённый текст на отдельные предложения, удаляет повторяющиеся предложения и приводит результат к стандартному виду.

Особенности:
- Разделителями предложений являются точка и символ новой строки.
- Сравнение предложений выполняется без учёта регистра символов.
- Повторяющиеся предложения сохраняются только в одном экземпляре.
- Перед обработкой удаляются начальные пробелы.
- В конце каждого сохранённого предложения добавляется точка.

### 1. Подсчёт повторений слов

Программа определяет, сколько раз каждое слово встречается в обработанном тексте.

Особенности:
- Регистр символов не учитывается.
- Слова разделяются пробелами и набором знаков пунктуации.
- Для каждого уникального слова выводится количество его вхождений.

Пример результата:

```text
hello : 2
world : 3
programming : 1
```

### 2. Разворот символов внутри слов

Каждое слово преобразуется путём изменения порядка его символов на обратный.

Порядок самих слов в предложении остаётся неизменным.

Пример:

```text
Original:
Hello, world! Programming is interesting.

Result:
olleH, dlrow! gnimmargorP si gnitseretni.
```

### 3. Удаление предложений с запятыми

Программа проверяет каждое предложение и исключает из результата те предложения, которые содержат хотя бы одну запятую.

Остальные предложения сохраняются без изменений.

### 4. Сортировка предложений

Программа сортирует предложения по убыванию ASCII-кода первого символа, не являющегося разделителем, начиная с пятой позиции предложения.

Если подходящий символ не найден, предложению присваивается значение `-1`.

Для сортировки используется стандартная функция `qsort()` с пользовательским компаратором.

### 5. Справочная информация

Выводит краткое описание основных режимов обработки текста.

### 9. Экспериментальная операция

В исходном коде также присутствует дополнительная операция, связанная с поиском отношений подстрок между предложениями.

Данная функциональность носит экспериментальный характер и не является завершённой частью проекта.

## Формат ввода

После запуска программы необходимо выбрать номер операции.

Затем вводится текст для обработки.

Основные правила:
- Для завершения ввода необходимо оставить пустую строку.
- Точки и символы новой строки используются для разделения предложений.
- Поддерживаются ASCII-символы.
- Ввод символов с кодами от 128 и выше не поддерживается.

## Сборка и запуск

Для сборки необходим компилятор C, например GCC или Clang.

### Linux / macOS

Клонирование репозитория:

```bash
git clone https://github.com/Arkakis41/c-text-processing-coursework.git
cd c-text-processing-coursework
```

Компиляция:

```bash
gcc -Wall -Wextra main.c -o text_processing
```

Запуск:

```bash
./text_processing
```

### Пример использования

Выбираем режим подсчёта повторений слов и вводим текст:

```text
1
Hello, world. Hello, C.
```

После пустой строки программа завершит ввод и выведет результат обработки.

Ожидаемый результат:

```text
hello : 2
world : 1
c : 1
```

## Особенности реализации

Проект написан на языке C и использует стандартные библиотеки:

- `stdio.h` — ввод и вывод данных.
- `stdlib.h` — динамическая память и сортировка.
- `string.h` — операции со строками.
- `ctype.h` — обработка символов и изменение регистра.

В реализации используются:
- Динамические массивы и строки.
- Функции `malloc()`, `realloc()` и `free()`.
- Функции обработки строк `strtok()`, `strlen()`, `strcpy()`, `strcmp()` и `strchr()`.
- Пользовательские структуры для хранения информации о словах и предложениях.
- Стандартная сортировка `qsort()`.

## Известные ограничения

Проект представляет собой учебную реализацию и не предназначен для использования в качестве полноценной библиотеки обработки текста.

В исходном коде присутствуют некоторые известные ограничения:

- Не все сценарии ошибок выделения памяти обрабатываются корректно.
- Есть проблемы с инициализацией отдельных переменных и обработкой конца входного потока.
- Освобождение динамически выделенной памяти реализовано не во всех сценариях.
- Экспериментальная операция № 9 требует дополнительной переработки.
- Обработка текста ограничена ASCII-символами и не поддерживает полноценную работу с Unicode.

Код сохранён в первоначальном учебном виде и не проходил последующий рефакторинг.

## Структура проекта

```text
c-text-processing-coursework/
├── main.c
└── README.md
```

## Статус проекта

**Completed — Archived Educational Project**

Проект завершён в рамках учебного задания. Дальнейшая разработка и исправление известных ограничений не планируются.

---

# English Version

# Text Processing — Coursework (C)

**C Programming Coursework | Option 4.6**

A console-based text processing application written in C. The project implements several operations on sentences and words, including duplicate sentence removal, word frequency counting, character reversal, sentence filtering, and sorting.

The project was developed as part of an academic C programming course in 2025.

---

## Table of Contents

- [About](#about)
- [Features](#features)
- [Available Operations](#available-operations)
- [Input Format](#input-format)
- [Build and Run](#build-and-run)
- [Implementation Details](#implementation-details)
- [Known Limitations](#known-limitations)
- [Project Structure](#project-structure)
- [Project Status](#project-status)

## About

The purpose of this coursework was to develop a console application capable of performing various operations on text using the C programming language.

The project focuses on:

- String and character array manipulation.
- Dynamic memory allocation and deallocation.
- Pointers and pointer-to-pointer operations.
- Structures and user-defined data types.
- Modular program organization.
- Text processing and transformation.

The application allows users to select an operation, enter text, and receive the processed result.

## Features

The application provides the following operations:

| ID | Operation | Description |
|---|---|---|
| 0 | Primary text processing | Removes duplicate sentences regardless of letter case. |
| 1 | Word frequency counting | Counts occurrences of each word regardless of letter case. |
| 2 | Word reversal | Reverses the characters within each word. |
| 3 | Sentence filtering | Removes sentences containing commas. |
| 4 | Sentence sorting | Sorts sentences in descending order by a specific ASCII character code. |
| 5 | Help | Displays information about available operations. |
| 9 | Experimental operation | Additional text processing based on substring relationships between sentences. |

## Available Operations

### 0. Primary Text Processing

The application splits the input text into individual sentences, removes duplicates, and normalizes the resulting text.

Features:
- Periods and newline characters are used as sentence delimiters.
- Sentence comparison is case-insensitive.
- Duplicate sentences are removed.
- Leading spaces are removed before processing.
- A period is appended to each retained sentence.

### 1. Word Frequency Counting

Counts how many times each word occurs in the processed text.

Features:
- Case-insensitive word comparison.
- Words are separated using spaces and a predefined set of punctuation characters.
- Each unique word is displayed together with its occurrence count.

Example output:

```text
hello : 2
world : 3
programming : 1
```

### 2. Word Reversal

Reverses the characters within each individual word.

The original order of words in each sentence remains unchanged.

Example:

```text
Original:
Hello, world! Programming is interesting.

Result:
olleH, dlrow! gnimmargorP si gnitseretni.
```

### 3. Sentence Filtering

Removes all sentences containing at least one comma.

Sentences without commas are preserved.

### 4. Sentence Sorting

Sorts sentences in descending order based on the ASCII code of the first non-separator character found at or after the fifth character position.

If no suitable character is found, the sorting key is set to `-1`.

The implementation uses the standard C library function `qsort()` with a custom comparison function.

### 5. Help

Displays a short description of the main text processing operations.

### 9. Experimental Operation

The original source code also contains an additional operation involving substring relationship detection between sentences.

This functionality is experimental and should not be considered a fully implemented feature.

## Input Format

After launching the application, the user must select an operation by entering its numeric identifier.

The text to be processed is then entered.

Input rules:
- Input is terminated by entering an empty line.
- Periods and newline characters are used to separate sentences.
- ASCII characters are supported.
- Characters with byte values of 128 or higher are not supported.

## Build and Run

A C compiler such as GCC or Clang is required.

### Linux / macOS

Clone the repository:

```bash
git clone https://github.com/Arkakis41/c-text-processing-coursework.git
cd c-text-processing-coursework
```

Compile the source code:

```bash
gcc -Wall -Wextra main.c -o text_processing
```

Run the application:

```bash
./text_processing
```

### Usage Example

Select word frequency counting and enter the following text:

```text
1
Hello, world. Hello, C.
```

After entering an empty line, the application processes the text.

Expected output:

```text
hello : 2
world : 1
c : 1
```

## Implementation Details

The project is written in C and uses the following standard libraries:

- `stdio.h` — input and output operations.
- `stdlib.h` — dynamic memory management and sorting.
- `string.h` — string manipulation.
- `ctype.h` — character processing and case conversion.

The implementation includes:

- Dynamically allocated arrays and strings.
- `malloc()`, `realloc()`, and `free()`.
- String manipulation functions such as `strtok()`, `strlen()`, `strcpy()`, `strcmp()`, and `strchr()`.
- Custom structures for storing word statistics and sentence sorting information.
- The standard `qsort()` sorting function.

## Known Limitations

This project is an educational implementation and is not intended to serve as a production-ready text processing library.

The original source code contains several known limitations:

- Not all memory allocation failures are handled correctly.
- Some variables are not properly initialized, and end-of-file handling is incomplete.
- Dynamically allocated memory is not released correctly in every execution path.
- Experimental operation 9 requires further development.
- Text processing is limited to ASCII and does not provide full Unicode support.

The source code is preserved in its original educational form and has not undergone subsequent refactoring.

## Project Structure

```text
c-text-processing-coursework/
├── main.c
└── README.md
```

## Project Status

**Completed — Archived Educational Project**

The project was completed as part of an academic coursework assignment. No further development or fixes for the known limitations are currently planned.
