#include "stock_return.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

// Test 1: Valid TCS historical price
void test_valid_tcs() {
    HistoricalPrice tcs("TCS", "2026-01-01", 3500.0);

    assert(tcs.get_symbol() == "TCS");
    assert(tcs.get_date() == "2026-01-01");
    assert(tcs.get_closing_price() == 3500.0);

    std::cout << "Test 1 passed: Valid TCS price\n";
}

// Test 2: Valid INFY historical price
void test_valid_infy() {
    HistoricalPrice infy("INFY", "2026-01-02", 1600.0);

    assert(infy.get_symbol() == "INFY");
    assert(infy.get_date() == "2026-01-02");
    assert(infy.get_closing_price() == 1600.0);

    std::cout << "Test 2 passed: Valid INFY price\n";
}

// Test 3: Empty stock symbol
void test_empty_symbol() {
    bool exception_caught = false;

    try {
        HistoricalPrice stock("", "2026-01-01", 3500.0);
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    std::cout << "Test 3 passed: Empty symbol rejected\n";
}

// Test 4: Empty historical date
void test_empty_date() {
    bool exception_caught = false;

    try {
        HistoricalPrice stock("TCS", "", 3500.0);
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    std::cout << "Test 4 passed: Empty date rejected\n";
}

// Test 5: Zero closing price
void test_zero_price() {
    bool exception_caught = false;

    try {
        HistoricalPrice stock("TCS", "2026-01-01", 0.0);
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    std::cout << "Test 5 passed: Zero price rejected\n";
}

// Test 6: Negative closing price
void test_negative_price() {
    bool exception_caught = false;

    try {
        HistoricalPrice stock("TCS", "2026-01-01", -100.0);
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    std::cout << "Test 6 passed: Negative price rejected\n";
}

// Test 7: NaN closing price
void test_nan_price() {
    bool exception_caught = false;

    try {
        HistoricalPrice stock(
            "TCS",
            "2026-01-01",
            std::numeric_limits<double>::quiet_NaN()
        );
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    std::cout << "Test 7 passed: NaN price rejected\n";
}

// Test 8: Infinite closing price
void test_infinite_price() {
    bool exception_caught = false;

    try {
        HistoricalPrice stock(
            "TCS",
            "2026-01-01",
            std::numeric_limits<double>::infinity()
        );
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    std::cout << "Test 8 passed: Infinite price rejected\n";
}

// Test 9: HistoricalStock constructor
void test_historical_stock_constructor() {
    HistoricalStock tcs("TCS");

    assert(tcs.get_symbol() == "TCS");
    assert(tcs.size() == 0);

    std::cout << "Test 9 passed: HistoricalStock constructor\n";
}

// Test 10: Empty stock symbol
void test_historical_stock_empty_symbol() {
    bool exception_caught = false;

    try {
        HistoricalStock stock("");
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 10 passed: Empty stock symbol rejected\n";
}

// Test 11: Add historical prices
void test_add_historical_prices() {
    HistoricalStock tcs("TCS");

    HistoricalPrice p1("TCS", "2026-01-01", 3500.0);
    HistoricalPrice p2("TCS", "2026-01-02", 3550.0);
    HistoricalPrice p3("TCS", "2026-01-03", 3600.0);

    tcs.add_price(p1);
    tcs.add_price(p2);
    tcs.add_price(p3);

    assert(tcs.size() == 3);

    std::cout << "Test 11 passed: Multiple historical prices added\n";
}

// Test 12: Reject mismatched stock symbol
void test_mismatched_symbol() {
    HistoricalStock tcs("TCS");

    HistoricalPrice infy("INFY", "2026-01-01", 1600.0);

    bool exception_caught = false;

    try {
        tcs.add_price(infy);
    }
    catch (const std::invalid_argument&) {
        exception_caught = true;
    }

    assert(exception_caught);
    assert(tcs.size() == 0);

    std::cout << "Test 12 passed: Mismatched symbol rejected\n";
}

// Test 13: Retrieve historical prices
void test_get_historical_prices() {
    HistoricalStock tcs("TCS");

    tcs.add_price(HistoricalPrice("TCS", "2026-01-01", 3500.0));
    tcs.add_price(HistoricalPrice("TCS", "2026-01-02", 3550.0));

    const auto& prices = tcs.get_price();

    assert(prices.size() == 2);
    assert(prices[0].get_closing_price() == 3500.0);
    assert(prices[1].get_closing_price() == 3550.0);

    std::cout << "Test 13 passed: Historical prices retrieved\n";
}

// Test 14: Positive daily return
void test_positive_daily_return() {
    HistoricalStock tcs("TCS");

    tcs.add_price(HistoricalPrice("TCS", "2026-01-01", 3500.0));
    tcs.add_price(HistoricalPrice("TCS", "2026-01-02", 3550.0));

    double actual = tcs.daily_return(1);
    double expected = 1.428571;

    assert(std::abs(actual - expected) < 0.0001);

    std::cout << "Test 14 passed: Positive daily return\n";
}

// Test 15: Negative daily return
void test_negative_daily_return() {
    HistoricalStock tcs("TCS");

    tcs.add_price(HistoricalPrice("TCS", "2026-01-01", 3550.0));
    tcs.add_price(HistoricalPrice("TCS", "2026-01-02", 3520.0));

    double actual = tcs.daily_return(1);
    double expected = -0.845070;

    assert(std::abs(actual - expected) < 0.0001);

    std::cout << "Test 15 passed: Negative daily return\n";
}

// Test 16: Index zero should throw exception
void test_daily_return_index_zero() {
    HistoricalStock tcs("TCS");

    tcs.add_price(HistoricalPrice("TCS", "2026-01-01", 3500.0));
    tcs.add_price(HistoricalPrice("TCS", "2026-01-02", 3550.0));

    bool exception_caught = false;

    try {
        tcs.daily_return(0);
    }
    catch (const std::out_of_range&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 16 passed: Index zero rejected\n";
}

// Test 17: Index beyond vector size
void test_daily_return_invalid_index() {
    HistoricalStock tcs("TCS");

    tcs.add_price(HistoricalPrice("TCS", "2026-01-01", 3500.0));
    tcs.add_price(HistoricalPrice("TCS", "2026-01-02", 3550.0));

    bool exception_caught = false;

    try {
        tcs.daily_return(5);
    }
    catch (const std::out_of_range&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 17 passed: Invalid index rejected\n";
}

// Test 18: Empty historical stock
void test_daily_return_empty_stock() {
    HistoricalStock tcs("TCS");

    bool exception_caught = false;

    try {
        tcs.daily_return(0);
    }
    catch (const std::out_of_range&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 18 passed: Empty stock rejected\n";
}

// Test 19: Empty stock throws logic_error
void test_empty_stock_cumulative_return() {
    HistoricalStock stock("TCS");

    try {
        stock.cumulative_return();
        assert(false && "Expected logic_error");
    }
    catch (const std::logic_error&) {
        std::cout << "Test 19 passed: Empty stock rejected\n";
    }
}

// Test 20: Single price returns 0%
void test_single_price_cumulative_return() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));

    assert(std::abs(stock.cumulative_return() - 0.0) < 0.0001);

    std::cout << "Test 20 passed: Single price cumulative return\n";
}

// Test 21: Positive cumulative return
void test_positive_cumulative_return() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 3550));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 3650));

    assert(std::abs(stock.cumulative_return() - 4.285714) < 0.0001);

    std::cout << "Test 21 passed: Positive cumulative return\n";
}

// Test 22: Negative cumulative return
void test_negative_cumulative_return() {
    HistoricalStock stock("INFY");

    stock.add_price(HistoricalPrice("INFY", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("INFY", "2026-01-02", 90));

    assert(std::abs(stock.cumulative_return() - (-10.0)) < 0.0001);

    std::cout << "Test 22 passed: Negative cumulative return\n";
}

// Test 23: Zero cumulative return
void test_zero_cumulative_return() {
    HistoricalStock stock("WIPRO");

    stock.add_price(HistoricalPrice("WIPRO", "2026-01-01", 500));
    stock.add_price(HistoricalPrice("WIPRO", "2026-01-02", 500));

    assert(std::abs(stock.cumulative_return() - 0.0) < 0.0001);

    std::cout << "Test 23 passed: Zero cumulative return\n";
}

// Test 24: Empty stock throws logic_error
void test_empty_stock_avg_daily_return() {
    HistoricalStock stock("TCS");

    try {
        stock.avg_daily_return();
        assert(false && "Expected logic_error");
    }
    catch (const std::logic_error&) {
        std::cout << "Test 24 passed: Empty stock rejected\n";
    }
}

// Test 25: Single price throws logic_error
void test_single_price_avg_daily_return() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));

    try {
        stock.avg_daily_return();
        assert(false && "Expected logic_error");
    }
    catch (const std::logic_error&) {
        std::cout << "Test 25 passed: Single price rejected\n";
    }
}

// Test 26: Positive average daily return
void test_positive_avg_daily_return() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 110));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 121));

    // Daily returns: 10% and 10%
    // Average: 10%
    assert(std::abs(stock.avg_daily_return() - 10.0) < 0.0001);

    std::cout << "Test 26 passed: Positive average daily return\n";
}

// Test 27: Negative average daily return
void test_negative_avg_daily_return() {
    HistoricalStock stock("INFY");

    stock.add_price(HistoricalPrice("INFY", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("INFY", "2026-01-02", 90));
    stock.add_price(HistoricalPrice("INFY", "2026-01-03", 81));

    // Daily returns: -10% and -10%
    // Average: -10%
    assert(std::abs(stock.avg_daily_return() - (-10.0)) < 0.0001);

    std::cout << "Test 27 passed: Negative average daily return\n";
}

// Test 28: Mixed positive and negative daily returns
void test_mixed_avg_daily_return() {
    HistoricalStock stock("WIPRO");

    stock.add_price(HistoricalPrice("WIPRO", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("WIPRO", "2026-01-02", 110));
    stock.add_price(HistoricalPrice("WIPRO", "2026-01-03", 100));

    // Daily returns: +10% and approximately -9.090909%
    // Average: approximately +0.454545%
    assert(std::abs(stock.avg_daily_return() - 0.45454545) < 0.0001);

    std::cout << "Test 28 passed: Mixed average daily return\n";
}

// Test 29: Empty stock minimum price rejected
void test_empty_minimum_price() {
    HistoricalStock stock("TCS");

    try {
        stock.minimum_price();
        assert(false && "Expected logic_error");
    }
    catch (const std::logic_error&) {
        std::cout << "Test 29 passed: Empty stock minimum price rejected\n";
    }
}

// Test 30: Empty stock maximum price rejected
void test_empty_maximum_price() {
    HistoricalStock stock("TCS");

    try {
        stock.maximum_price();
        assert(false && "Expected logic_error");
    }
    catch (const std::logic_error&) {
        std::cout << "Test 30 passed: Empty stock maximum price rejected\n";
    }
}

// Test 31: Correct minimum closing price
void test_minimum_price() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 3550));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 3420));
    stock.add_price(HistoricalPrice("TCS", "2026-01-04", 3600));
    stock.add_price(HistoricalPrice("TCS", "2026-01-05", 3650));

    assert(std::abs(stock.minimum_price() - 3420.0) < 0.0001);

    std::cout << "Test 31 passed: Minimum closing price\n";
}

// Test 32: Correct maximum closing price
void test_maximum_price() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 3550));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 3420));
    stock.add_price(HistoricalPrice("TCS", "2026-01-04", 3600));
    stock.add_price(HistoricalPrice("TCS", "2026-01-05", 3650));

    assert(std::abs(stock.maximum_price() - 3650.0) < 0.0001);

    std::cout << "Test 32 passed: Maximum closing price\n";
}

// Test 33: Minimum and maximum historical records
void test_min_max_price_records() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 3550));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 3420));
    stock.add_price(HistoricalPrice("TCS", "2026-01-04", 3600));
    stock.add_price(HistoricalPrice("TCS", "2026-01-05", 3650));

    const HistoricalPrice& min_record = stock.min_price_record();
    const HistoricalPrice& max_record = stock.max_price_record();

    assert(min_record.get_closing_price() == 3420.0);
    assert(min_record.get_date() == "2026-01-03");

    assert(max_record.get_closing_price() == 3650.0);
    assert(max_record.get_date() == "2026-01-05");

    std::cout << "Test 33 passed: Minimum and maximum historical records\n";
}

//Test 34;
void test_average_price() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 200));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 300));

    assert(std::abs(stock.average_price() - 200.0) < 1e-9);

    std::cout << "Test 34 passed: Average closing price\n";
}

//Test 35;
void test_empty_average_price() {
    HistoricalStock stock("TCS");

    bool exception_caught = false;

    try {
        stock.average_price();
    }
    catch (const std::logic_error&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 35 passed: Empty stock average rejected\n";
}

//Test 36;
void test_median_odd() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 300));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 200));

    assert(std::abs(stock.median_price() - 200.0) < 1e-9);

    std::cout << "Test 36 passed: Median with odd observations\n";
}

//Test 37;
void test_median_even() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 400));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 200));
    stock.add_price(HistoricalPrice("TCS", "2026-01-04", 300));

    assert(std::abs(stock.median_price() - 250.0) < 1e-9);

    std::cout << "Test 37 passed: Median with even observations\n";
}

//Test 38;
void test_empty_median() {
    HistoricalStock stock("TCS");

    bool exception_caught = false;

    try {
        stock.median_price();
    }
    catch (const std::logic_error&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 38 passed: Empty stock median rejected\n";
}

//Test 39;
void test_price_range() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 3500));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 3650));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 3420));

    assert(std::abs(stock.price_range() - 230.0) < 1e-9);

    std::cout << "Test 39 passed: Historical price range\n";
}

//Test 40;
void test_price_stddev() {
    HistoricalStock stock("TCS");

    stock.add_price(HistoricalPrice("TCS", "2026-01-01", 100));
    stock.add_price(HistoricalPrice("TCS", "2026-01-02", 200));
    stock.add_price(HistoricalPrice("TCS", "2026-01-03", 300));

    assert(std::abs(stock.price_stddev() - 81.649658) < 1e-5);

    std::cout << "Test 40 passed: Population price standard deviation\n";
}

//Test 41;
void test_empty_price_stddev() {
    HistoricalStock stock("TCS");

    bool exception_caught = false;

    try {
        stock.price_stddev();
    }
    catch (const std::logic_error&) {
        exception_caught = true;
    }

    assert(exception_caught);

    std::cout << "Test 41 passed: Empty stock standard deviation rejected\n";
}

int main() {
    test_valid_tcs();
    test_valid_infy();
    test_empty_symbol();
    test_empty_date();
    test_zero_price();
    test_negative_price();
    test_nan_price();
    test_infinite_price();
    test_historical_stock_constructor();
    test_historical_stock_empty_symbol();
    test_add_historical_prices();
    test_mismatched_symbol();
    test_get_historical_prices();
    test_positive_daily_return();
    test_negative_daily_return();
    test_daily_return_index_zero();
    test_daily_return_invalid_index();
    test_daily_return_empty_stock();
    test_empty_stock_cumulative_return();
    test_single_price_cumulative_return();
    test_positive_cumulative_return();
    test_negative_cumulative_return();
    test_zero_cumulative_return();
    test_empty_stock_avg_daily_return();
    test_single_price_avg_daily_return();
    test_positive_avg_daily_return();
    test_negative_avg_daily_return();
    test_mixed_avg_daily_return();
    test_empty_minimum_price();
    test_empty_maximum_price();
    test_minimum_price();
    test_maximum_price();
    test_min_max_price_records();
    test_average_price();
    test_empty_average_price();
    test_median_odd();
    test_median_even();
    test_empty_median();
    test_price_range();
    test_price_stddev();
    test_empty_price_stddev();

    std::cout << "\nAll Project 03 tests passed!\n";
    
    return 0;
};