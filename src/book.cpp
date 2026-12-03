#include <orderbook/Book.hpp>

namespace {
    
    int tradeCalculation(Order& order, Order& orderFront) {
        int tradeQuantity;

        if (order.units >= orderFront.units) {
            tradeQuantity = orderFront.units;
        }
        else {
            tradeQuantity = order.units;
        }

        order.units -= tradeQuantity;
        orderFront.units -= tradeQuantity;

        return tradeQuantity;
        }

}



bool Book::hasOrder(int orderID) const {
    return (orderLocations.count(orderID) == 1);
}   

std::optional<int> Book::bestBid() const {
    if (bids.empty()) {
        return std::nullopt;
    }
        return bids.begin()->first;
}

std::optional<int> Book::bestAsk() const {
    if (asks.empty()) {
        return std::nullopt;
    }
        return asks.begin()->first;
}

void Book::restOrder(Order order) {
    if (order.units > 0) {

        if (order.isBuy) { 
                auto& level = bids[order.price];
                level.push_back(order);

                auto it = std::prev(level.end());
                orderLocations[order.id] = OrderLocation{order.price, it};
                }
        else { 
                auto& level = asks[order.price];
                level.push_back(order);

                auto it = std::prev(level.end());
                orderLocations[order.id] = OrderLocation{order.price, it};
                }
        }
} 

void Book::match(Order& order, bool isLimit, std::vector<Trade>& trades) {
    if(order.isBuy) {
        while (order.units != 0 && !asks.empty()
                && (!isLimit || order.price >= asks.begin()->first)) {
                    
                    auto& orders = asks.begin()->second;
                    int tradeQuantity = tradeCalculation(order, orders.front());
                    
                    Trade newTrade = {
                        order.id,
                        orders.front().id,
                        asks.begin()->first, 
                        tradeQuantity
                    };
                    trades.push_back(newTrade);
                    
                    if (orders.front().units == 0) {
                        auto id = orders.front().id;
                        orderLocations.erase(id);
                        orders.pop_front();
                    }
                    if (orders.empty()) {
                        asks.erase(asks.begin());
                    }

                }
            }
    else {
        while (order.units != 0 && !bids.empty()
                && (!isLimit || order.price <= bids.begin()->first)) {
                    
                    auto& orders = bids.begin()->second;
                    int tradeQuantity = tradeCalculation(order, orders.front());
                    
                    Trade newTrade = {
                        orders.front().id,
                        order.id,
                        bids.begin()->first, 
                        tradeQuantity
                    };
                    trades.push_back(newTrade);
                    
                    if (orders.front().units == 0) {
                        auto id = orders.front().id;
                        orderLocations.erase(id);
                        orders.pop_front();
                    }
                    if (orders.empty()) {
                        bids.erase(bids.begin());
                    }

                }

            }
}

std::vector<Trade> Book::addLimitOrder(Order order) {
    std::vector<Trade> trades;
    if (order.price < 0 || order.units <= 0) {
        return trades;
    }
        match(order, true, trades);
        restOrder(order);
        return trades;
    }

std::vector<Trade> Book::marketOrder(Order order) {
    std::vector<Trade> trades;
    if (order.units <= 0) {
        return trades;
    }
        match(order, false, trades);
        return trades;
    }

bool Book::cancel(int orderID) {
    auto it = orderLocations.find(orderID);
    if (it == orderLocations.end()) {
        return false;
    }
    
    const auto& location = it->second;
    if (location.location->isBuy) {
        auto level = bids.find(location.price);

        level->second.erase(location.location);
        if (level->second.empty()) {
            bids.erase(level);
        }

        orderLocations.erase(it);
    }
    else if (!location.location->isBuy) {
        auto level = asks.find(location.price);

        level->second.erase(location.location);
        if (level->second.empty()) {
            asks.erase(level);
        }

        orderLocations.erase(it);
    }
    
    return true;

}