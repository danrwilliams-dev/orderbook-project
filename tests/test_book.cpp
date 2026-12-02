#include <iostream>
#include <orderbook/Book.hpp>
#include <string>
#include <cstdlib>
#include <utility>
#include <limits>

int failure = 0;

int randInt(int x, int y) {
    int range = abs(y - x);
    int num = (rand() % range) + x;
    return num;
}

void assert(bool pass, const std::string& errorMessage) {
    if (!pass) {
        std::cout << errorMessage << std::endl;
        failure += 1;
    }
}

auto setup() {
    Book book;
    std::vector<Trade> trades;
    return std::pair{book, trades};
}

void testFullyFilled() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 5, false};
    Order buyOrder = {2, sellOrder.price + 100, 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);


    assert(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    assert(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    assert(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    assert(t.price == sellOrder.price, "Trade price is incorrect");
    assert(t.units == sellOrder.units, "Trade units is incorrect");

    assert(!book.bestBid().has_value(), "All bids are filled");
    assert(!book.hasOrder(sellOrder.id), "ID found");
}

void testPartiallyFilledRestingSell() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 10, false};
    Order buyOrder = {2, sellOrder.price + 100, 8, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    assert(!trades.empty(), "Trades is empty");
    
    const Trade& t = trades.at(0);
    assert(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    assert(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    assert(t.price == sellOrder.price, "Trade price is incorrect");
    assert(t.units == buyOrder.units, "Trade units is incorrect");

    assert(!book.bestBid().has_value(), "All bids are filled");
    assert(book.hasOrder(sellOrder.id), "Sell order is not in book");
    assert(book.bestAsk().has_value() && book.bestAsk().value() == sellOrder.price, "Best ask price is incorrect");
}

void testPartiallyFilledRestingBuy() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};
    Order buyOrder = {2, sellOrder.price + 100, 10, true};

    book.addLimitOrder(buyOrder);
    trades = book.addLimitOrder(sellOrder);

    assert(!trades.empty(), "Trades is empty");
    
    const Trade& t = trades.at(0);
    assert(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    assert(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    assert(t.price == buyOrder.price, "Trade price is incorrect");
    assert(t.units == sellOrder.units, "Trade units is incorrect");

    assert(!book.bestAsk().has_value(), "All asks are filled");
    assert(book.hasOrder(buyOrder.id), "Buy order is not in book");
    assert(book.bestBid().has_value() && book.bestBid().value() == buyOrder.price, "Best bid price is incorrect");
}

void testIncomingOrderIsBiggerThanRestingOrder() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};
    Order buyOrder = {2, sellOrder.price + 100, 10, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    assert(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    assert(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    assert(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    assert(t.price == sellOrder.price, "Trade price is incorrect");
    assert(t.units == sellOrder.units, "Trade units is incorrect");

    assert(!book.bestAsk().has_value(), "All asks are filled");
    assert(book.hasOrder(buyOrder.id), "Buy order is not in book");
    assert(book.bestBid().has_value() && book.bestBid().value() == buyOrder.price, "Best bid price is incorrect");
}

void testCancellingBuyOrder() {
    auto [book, trades] = setup();
    Order buyOrder = {2, randInt(1000, 10000), 5, true};

    book.addLimitOrder(buyOrder);

    book.cancel(buyOrder.id);

    assert(!book.hasOrder(buyOrder.id), "Buy order is in book");

}

void testCancellingSellOrder() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};

    book.addLimitOrder(sellOrder);

    book.cancel(sellOrder.id);

    assert(!book.hasOrder(sellOrder.id), "Sell order is in book");

}


void testNegativeBuyPrice() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 5, false};
    Order buyOrder = {2, -10000, 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    assert(trades.empty(), "Trades is not empty");
    assert(!book.hasOrder(buyOrder.id), "Negative buy order should not be in the book");
}

void testNegativeSellPrice() {
    auto [book, trades] = setup();
    Order sellOrder = {1, -10000, 5, false};
    Order buyOrder = {2, randInt(1000, 10000), 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    assert(trades.empty(), "Trades is not empty");
    assert(!book.hasOrder(sellOrder.id), "Negative sell order should not be in book");
}

void testNegativeBuyUnits() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 5, false};
    Order buyOrder = {2, 10000, -5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    assert(trades.empty(), "Trades is not empty");
    assert(!book.hasOrder(buyOrder.id), "Negative buy order should not be in the book");
}

void testNegativeSellUnits() {
    auto [book, trades] = setup();
    Order sellOrder = {1, 10000, -5, false};
    Order buyOrder = {2, randInt(1000, 10000), 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    assert(trades.empty(), "Trades is not empty");
    assert(!book.hasOrder(sellOrder.id), "Negative sell order should not be in book");
}



int main() {
    testFullyFilled(); 
    testPartiallyFilledRestingSell();
    testPartiallyFilledRestingBuy();
    testIncomingOrderIsBiggerThanRestingOrder();
    testNegativeBuyPrice();
    testNegativeBuyUnits();
    testNegativeSellPrice();
    testNegativeSellUnits();
    testCancellingBuyOrder();
    testCancellingSellOrder();

    return failure;
}

