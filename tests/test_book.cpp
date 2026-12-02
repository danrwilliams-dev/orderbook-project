#include <iostream>
#include <orderbook/Book.hpp>
#include <string>

int failure = 0;

void checkHelper(bool passed, const std::string& message) {
    if (!passed) {
        std::cout << message <<std::endl;
        failure += 1;
    }
}
int main() {
    Book book;
    Order order1 = {1, 10000, 5, true};
    std::vector<Trade> trades = book.addLimitOrder(order1);

    checkHelper(trades.empty(), "Trades is empty");
    checkHelper(book.bestBid().has_value() 
                && book.bestBid().value() == order1.price,
                "Price does not eq price");
    checkHelper(book.hasOrder(order1.id), "No ID");


    return failure;
}

