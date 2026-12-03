#include <iostream>
#include <string>
#include <orderbook/Book.hpp>

int main() {
    Book book;

    book.addLimitOrder({1, 102, 10, false});
    book.addLimitOrder({2, 100, 5, true});

    auto trades = book.addLimitOrder({3, 102, 6, true});
    for (const auto& t : trades) {
        std::cout << "Trade: buy#" << t.buyID << " sell#" << t.sellID
                  << " @ " << t.price << " x " << t.units << '\n';
    }

    std::cout << "Cancel #2: " << (book.cancel(2) ? "ok" : "missing") << '\n';
    std::cout << "Best ask: " << (book.bestAsk() ? std::to_string(*book.bestAsk()) : "none") << '\n';
    return 0;
}
