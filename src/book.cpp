#include <orderbook/Book.hpp>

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
std::vector<Trade> Book::addLimitOrder(Order order) {
    std::vector<Trade> trades;
    if (order.isBuy) {  
        while (order.units != 0 && !asks.empty() 
               && order.price >= asks.begin()->first) {
            
            auto& orders = asks.begin()->second;
            int tradeQuantity;
            if (order.units >= orders.front().units) {
                tradeQuantity = orders.front().units;
            }
            else {
                tradeQuantity = order.units;
            }

            order.units -= tradeQuantity;
            orders.front().units -= tradeQuantity;
            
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
        if (order.units > 0) {
                auto& level = bids[order.price];
                level.push_back(order);

                auto it = std::prev(level.end());
                orderLocations[order.id] = OrderLocation{order.price, it};
            }
    }

    if (!order.isBuy) {  
        while (order.units != 0 && !bids.empty() 
               && order.price <= bids.begin()->first) {
            
            auto& orders = bids.begin()->second;
            int tradeQuantity;
            if (order.units >= orders.front().units) {
                tradeQuantity = orders.front().units;
            }
            else {
                tradeQuantity = order.units;
            }

            order.units -= tradeQuantity;
            orders.front().units -= tradeQuantity;
            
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
        if (order.units > 0) {
                auto& level = asks[order.price];
                level.push_back(order);

                auto it = std::prev(level.end());
                orderLocations[order.id] = OrderLocation{order.price, it};
            }
    }
    
    
    return trades;
}