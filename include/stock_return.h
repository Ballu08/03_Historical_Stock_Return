#ifndef STOCK_RETURN_H
#define STOCK_RETURN_H

#include<string>
#include<cmath>
#include<stdexcept>
#include<vector>

class HistoricalPrice{
    private:
        std::string symbol;
        std::string historical_date;
        double closing_price{};

    public:
        //constructor
        HistoricalPrice(const std::string& sym, const std::string& date, double cls_price);    
        
        //getter
        const std::string& get_symbol() const;
        const std::string& get_date() const;        
        double get_closing_price() const;

};

class HistoricalStock{
    private:
        std::string symbol;
        std::vector<HistoricalPrice> prices;
    
    public:
        explicit HistoricalStock(const std::string& sym);

        void add_price(const HistoricalPrice& price);
        std::size_t size() const;
        const std::string& get_symbol() const;
        const std::vector<HistoricalPrice>& get_price()const;

        double daily_return(std::size_t index) const;
        double cumulative_return() const;
        double avg_daily_return() const;
        double minimum_price() const;
        double maximum_price() const;
        const HistoricalPrice& max_price_record() const;
        const HistoricalPrice& min_price_record() const;

        //Price statistics
        double average_price() const;
        double median_price() const;
        double price_range() const;
        double price_stddev() const;
};



#endif