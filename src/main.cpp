#include "stock_return.h"
#include<iostream>

int main(){

    HistoricalStock tcs("TCS");
    
    tcs.add_price(HistoricalPrice("TCS","2026-01-01",3500.0));
    tcs.add_price(HistoricalPrice("TCS","2026-02-01",3550.0));
    tcs.add_price(HistoricalPrice("TCS","2026-03-01",3520.0));
    tcs.add_price(HistoricalPrice("TCS","2026-04-01",3600.0));
    tcs.add_price(HistoricalPrice("TCS","2026-05-01",3650.0));

    double result = tcs.daily_return(1);
    double cResult = tcs.cumulative_return();
    double d_result = tcs.avg_daily_return();
    double min_price = tcs.minimum_price();
    double max_price = tcs.maximum_price();
    double avg_price = tcs.average_price();
    double median = tcs.median_price();
    double price_range = tcs.price_range();
    double price_stdev = tcs.price_stddev();


    std::cout<<"Minimum price: "<<min_price <<std::endl;
    std::cout<<"Maximum price: "<<max_price <<std::endl;
    std::cout<<"Daily return : "<<result <<"% "<<std::endl;
    std::cout<<"Cumulative return : "<<cResult <<"% "<<std::endl;
    std::cout<<"Daily average return: "<<d_result <<"% "<<std::endl;
    std::cout<<"Average price: "<<avg_price <<std::endl;
    std::cout<<"Median of stock: "<<median <<std::endl;
    std::cout<<"Price range: "<<price_range <<std::endl;
    std::cout<<"Price standard deviation: "<<price_stdev << std::endl;

    return 0;
}