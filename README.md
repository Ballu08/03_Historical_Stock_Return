# Complete Project 03: Historical Stock Return Calculator

## Overview

The Historical Stock Return Calculator is a C++ financial analysis project designed to calculate and analyze historical stock prices and returns.

The project uses Object-Oriented Programming (OOP), STL containers, mathematical calculations, and exception handling to build a reusable historical stock analysis system.

It is part of my C++ Quant Developer learning roadmap, with a long-term focus on quantitative finance and High-Frequency Trading (HFT).

## Project Structure

```text
03_historical_stock_return/
│
├── include/
│   └── stock_return.h
│
├── src/
│   ├── main.cpp
│   └── stock_return.cpp
│
├── tests/
│   └── test_stock_return.cpp
│
├── README.md
└── .gitignore
```

## Features Implemented

### 1. Historical Price Management
- Store historical stock prices.
- Validate stock symbols and dates.
- Validate closing prices.
- Reject invalid, zero, negative, NaN, and infinite prices.
- Maintain chronological price records.

### 2. Historical Return Calculations
- Daily historical return.
- Cumulative historical return.
- Average daily return.

### 3. Historical Price Analysis
- Minimum closing price.
- Maximum closing price.
- Retrieve minimum price record.
- Retrieve maximum price record.

### 4. Historical Price Statistics
- Average closing price.
- Median closing price.
- Historical price range.
- Population standard deviation.

### 5. Error Handling
- Invalid stock symbol detection.
- Invalid historical price detection.
- Symbol mismatch detection.
- Out-of-range index handling.
- Empty historical stock handling.
- Exception-based validation.

## Technologies Used

- C++
- C++17
- GCC Compiler
- Linux (Ubuntu)
- STL
- Git and GitHub

## Compilation

Compile the project tests:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
tests/test_stock_return.cpp src/stock_return.cpp \
-o test_stock_return
```

Run tests:

```bash
./test_stock_return
```

Compile the main application:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude \
src/main.cpp src/stock_return.cpp \
-o stock_return_app
```

Run:

```bash
./stock_return_app
```

## Testing

The project currently includes 41 unit tests covering:

- Historical price validation.
- Historical stock construction.
- Adding and retrieving historical prices.
- Daily return calculations.
- Cumulative return calculations.
- Average daily return.
- Minimum and maximum prices.
- Minimum and maximum historical records.
- Average and median closing prices.
- Historical price range.
- Population standard deviation.
- Empty-stock exception handling.

**Current Test Status: 41/41 tests passed.**

## Learning Objectives

Through this project, I am developing practical knowledge of:

- C++ classes and encapsulation.
- Constructors and validation.