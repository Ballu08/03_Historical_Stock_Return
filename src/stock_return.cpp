#include "stock_return.h"
#include<string>
#include<cmath>
#include<stdexcept>
#include<vector>
#include<algorithm>

HistoricalPrice::HistoricalPrice(const std::string& sym, const std::string& date, double cls_price): 
    symbol(sym), historical_date(date), closing_price(cls_price){
        if(symbol.empty()){
            throw std::invalid_argument("Stock symbol can not be empty!");
        }
        
        if(historical_date.empty()){
            throw std::invalid_argument("Histrocal date can't be empty!");
        }

        if(!std::isfinite(closing_price) || closing_price <= 0){
            throw std::invalid_argument("Closing price must be finite and greater than zero!");
        }
    }

const std::string& HistoricalPrice::get_symbol() const{
    return symbol;
}

const std::string& HistoricalPrice::get_date() const{
    return historical_date;            
}

double HistoricalPrice::get_closing_price() const{
    return closing_price;
}


HistoricalStock::HistoricalStock(const std::string& sym):symbol(sym){
    if(symbol.empty()){
        throw std::invalid_argument("Stock symbol can not be empty!");
    }
}

void HistoricalStock::add_price(const HistoricalPrice& price){
    if(price.get_symbol() != symbol){
        throw std::invalid_argument("Symbol mistmatch!");
    }

    prices.push_back(price);
}

std::size_t HistoricalStock::size() const{
    return prices.size();
}

const std::string& HistoricalStock::get_symbol() const{
    return symbol;
}

const std::vector<HistoricalPrice>& HistoricalStock::get_price()const{
    return prices;
}

double HistoricalStock::daily_return(std::size_t index) const{
    if(index ==0 || index >= prices.size()){
        throw std::out_of_range("Index is out of range of stock list!");
    }
    double current_price = prices[index].get_closing_price();
    double previous_price = prices[index-1].get_closing_price();
    double result =((current_price - previous_price)/ previous_price) * 100;

    return result;
}

double HistoricalStock::cumulative_return() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    //double Pinitial = prices[0].get_closing_price();
    double Pinitial = prices.front().get_closing_price();
    //double Pfinal = prices[prices.size()-1].get_closing_price();
    double Pfinal = prices.back().get_closing_price();
    double result = ((Pfinal/Pinitial) -1.0) * 100.0;
    return result;
}

double HistoricalStock::avg_daily_return() const{
    if(prices.size() < 2){
        throw std::logic_error("Stock is empty!");
    }
    double total_return = 0.0;
    for(std::size_t i=1; i <prices.size() ;++i){
        double treturn = daily_return(i);
        total_return += treturn;
    }
    double avg_return = total_return / (prices.size()-1);
    return avg_return;
}

double HistoricalStock::minimum_price() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    double small = prices[0].get_closing_price();
    for(std::size_t i=0; i<prices.size(); i++){
        if(small > prices[i].get_closing_price()){
            small = prices[i].get_closing_price();
        }
    }
    return small;
}

double HistoricalStock::maximum_price() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    double large = prices[0].get_closing_price();
    for(std::size_t i=0; i<prices.size(); i++){
        if(large < prices[i].get_closing_price()){
            large = prices[i].get_closing_price();
        }
    }
    return large;
}

const HistoricalPrice& HistoricalStock::max_price_record() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    const HistoricalPrice* largest = &prices[0];
    for(const HistoricalPrice& l : prices){
        if(l.get_closing_price() > largest ->get_closing_price()){
            largest = &l;
        }
    }
    return *largest;
}

const HistoricalPrice& HistoricalStock::min_price_record() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    const HistoricalPrice* smallest = &prices[0];
    for(const HistoricalPrice& s: prices){
        if(s.get_closing_price() < smallest ->get_closing_price()){
            smallest =&s;
        }
    } 
    return *smallest;
}

double HistoricalStock::average_price() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    double total_price{};
    for(const HistoricalPrice& p: prices){
        total_price += p.get_closing_price();
    }
    double avg_price = total_price / prices.size();

    return avg_price;
}

double HistoricalStock::median_price() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }

    std::vector<double> closing_price;

    for(const HistoricalPrice& p: prices){
        closing_price.push_back(p.get_closing_price());
    }

    std::sort(closing_price.begin(), closing_price.end());
    
    std::size_t middle = closing_price.size() / 2;

    if(closing_price.size() % 2 != 0){
        return closing_price[middle];         
    }

    double median =(closing_price[middle-1] + closing_price[middle]) / 2.0;

    return median;
    
}

double HistoricalStock::price_range() const{
    double range = maximum_price() - minimum_price();
    return range;
}

double HistoricalStock::price_stddev() const{
    if(prices.empty()){
        throw std::logic_error("Stock is empty!");
    }
    double avg_price = average_price();
    double sum_sqrd{};

    for(const HistoricalPrice& p: prices){
        double price = p.get_closing_price() - avg_price;
        sum_sqrd += (price*price);
    }
    double variance = sum_sqrd / prices.size();
    
    double std_dev = std::sqrt(variance);

    return std_dev;

}