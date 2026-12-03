#pragma once

#include <orderbook/Order.hpp>
#include <orderbook/Trade.hpp>
#include <functional>
#include <optional>
#include <unordered_map>
#include <map>
#include <vector>
#include <list>
#include <iterator>

struct OrderLocation {
    int price;
    std::list<Order>::iterator location;
};

class Book {
public:
    std::vector<Trade> addLimitOrder(Order order);
    std::vector<Trade> marketOrder(Order order);
    std::optional<int> bestBid() const;
    std::optional<int> bestAsk() const;
    bool hasOrder(int orderID) const;
    bool cancel(int orderID);
    


private:
    std::map<int, std::list<Order>, std::greater<int>> bids;
    std::map<int, std::list<Order>> asks;
    std::unordered_map<int, OrderLocation> orderLocations;
    void match(Order& order, bool isLimit, std::vector<Trade>& trades);
    void restOrder(Order order);
};



