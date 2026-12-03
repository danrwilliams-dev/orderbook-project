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

void expect(bool pass, const std::string& errorMessage) {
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


    expect(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == sellOrder.price, "Trade price is incorrect");
    expect(t.units == sellOrder.units, "Trade units is incorrect");

    expect(!book.bestBid().has_value(), "All bids are filled");
    expect(!book.hasOrder(sellOrder.id), "ID found");
}

void testPartiallyFilledRestingSell() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 10, false};
    Order buyOrder = {2, sellOrder.price + 100, 8, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    expect(!trades.empty(), "Trades is empty");
    
    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == sellOrder.price, "Trade price is incorrect");
    expect(t.units == buyOrder.units, "Trade units is incorrect");

    expect(!book.bestBid().has_value(), "All bids are filled");
    expect(book.hasOrder(sellOrder.id), "Sell order is not in book");
    expect(book.bestAsk().has_value() && book.bestAsk().value() == sellOrder.price, "Best ask price is incorrect");
}

void testPartiallyFilledRestingBuy() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};
    Order buyOrder = {2, sellOrder.price + 100, 10, true};

    book.addLimitOrder(buyOrder);
    trades = book.addLimitOrder(sellOrder);

    expect(!trades.empty(), "Trades is empty");
    
    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == buyOrder.price, "Trade price is incorrect");
    expect(t.units == sellOrder.units, "Trade units is incorrect");

    expect(!book.bestAsk().has_value(), "All asks are filled");
    expect(book.hasOrder(buyOrder.id), "Buy order is not in book");
    expect(book.bestBid().has_value() && book.bestBid().value() == buyOrder.price, "Best bid price is incorrect");
}

void testIncomingOrderIsBiggerThanRestingOrder() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};
    Order buyOrder = {2, sellOrder.price + 100, 10, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    expect(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == sellOrder.price, "Trade price is incorrect");
    expect(t.units == sellOrder.units, "Trade units is incorrect");

    expect(!book.bestAsk().has_value(), "All asks are filled");
    expect(book.hasOrder(buyOrder.id), "Buy order is not in book");
    expect(book.bestBid().has_value() && book.bestBid().value() == buyOrder.price, "Best bid price is incorrect");
}

void testCancellingBuyOrder() {
    auto [book, trades] = setup();
    Order buyOrder = {2, randInt(1000, 10000), 5, true};

    book.addLimitOrder(buyOrder);

    book.cancel(buyOrder.id);

    expect(!book.hasOrder(buyOrder.id), "Buy order is in book");

}

void testCancellingSellOrder() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};

    book.addLimitOrder(sellOrder);

    book.cancel(sellOrder.id);

    expect(!book.hasOrder(sellOrder.id), "Sell order is in book");

}


void testNegativeBuyPrice() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 5, false};
    Order buyOrder = {2, -10000, 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    expect(trades.empty(), "Trades is not empty");
    expect(!book.hasOrder(buyOrder.id), "Negative buy order should not be in the book");
}

void testNegativeSellPrice() {
    auto [book, trades] = setup();
    Order sellOrder = {1, -10000, 5, false};
    Order buyOrder = {2, randInt(1000, 10000), 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    expect(trades.empty(), "Trades is not empty");
    expect(!book.hasOrder(sellOrder.id), "Negative sell order should not be in book");
}

void testNegativeBuyUnits() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 5, false};
    Order buyOrder = {2, 10000, -5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    expect(trades.empty(), "Trades is not empty");
    expect(!book.hasOrder(buyOrder.id), "Negative buy order should not be in the book");
}

void testNegativeSellUnits() {
    auto [book, trades] = setup();
    Order sellOrder = {1, 10000, -5, false};
    Order buyOrder = {2, randInt(1000, 10000), 5, true};

    book.addLimitOrder(sellOrder);
    trades = book.addLimitOrder(buyOrder);

    expect(trades.empty(), "Trades is not empty");
    expect(!book.hasOrder(sellOrder.id), "Negative sell order should not be in book");
}

void testMarketBuyFullyFilled() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};
    Order buyOrder = {2, 0, 8, true};

    book.addLimitOrder(sellOrder);
    trades = book.marketOrder(buyOrder);

    expect(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == sellOrder.price, "Trade price is incorrect");
    expect(t.units == sellOrder.units, "Trade units is incorrect");

    expect(!book.bestAsk().has_value(), "Best Ask is not empty");
    expect(!book.hasOrder(sellOrder.id), "Book has Sell order");
    expect(!book.hasOrder(buyOrder.id), "Book has Buy order");

}

void testMarketSellFullyFilled() {
    auto [book, trades] = setup();
    Order sellOrder = {2, 0, 8, false};
    Order buyOrder = {1, randInt(1000, 10000), 8, true};

    book.addLimitOrder(buyOrder);
    trades = book.marketOrder(sellOrder);

    expect(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == buyOrder.price, "Trade price is incorrect");
    expect(t.units == sellOrder.units, "Trade units is incorrect");

    expect(!book.bestBid().has_value(), "Best Bid is not empty");
    expect(!book.hasOrder(sellOrder.id), "Book has Sell order");
    expect(!book.hasOrder(buyOrder.id), "Book has Buy order");

}

void testMarketBuySweepsPriceLevels() {
    auto [book, trades] = setup();
    Order sellOrderId1 = {1, randInt(1000, 10000), 4, false};
    Order sellOrderId2 = {2, randInt(10000, 20000), 4, false};
    Order buyOrder = {3, 0, 8, true};

    book.addLimitOrder(sellOrderId1);
    book.addLimitOrder(sellOrderId2);
    trades = book.marketOrder(buyOrder);

    expect(!trades.empty(), "Trades is empty");
    expect(trades.size() == 2, "Trades size is not 2");

    const Trade& t1 = trades.at(0);
    expect(t1.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t1.sellID == sellOrderId1.id, "Trade sellID is incorrect");
    expect(t1.price == sellOrderId1.price, "Trade price is incorrect");
    expect(t1.units == sellOrderId1.units, "Trade units is incorrect");

    const Trade& t2 = trades.at(1);
    expect(t2.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t2.sellID == sellOrderId2.id, "Trade sellID is incorrect");
    expect(t2.price == sellOrderId2.price, "Trade price is incorrect");
    expect(t2.units == sellOrderId2.units, "Trade units is incorrect");

    expect(!book.bestAsk().has_value(), "Best Ask is not empty");
    expect(!book.hasOrder(sellOrderId1.id), "Book has Sell order 1");
    expect(!book.hasOrder(sellOrderId2.id), "Book has Sell order 2");
    expect(!book.hasOrder(buyOrder.id), "Book has Buy order");
}

void testMarketSellSweepsPriceLevels() {
    auto [book, trades] = setup();
    Order sellOrder = {1, 0, 8, false};
    Order buyOrderId2 = {2, randInt(1000, 10000), 5, true};
    Order buyOrderId3 = {3, randInt(10000, 20000), 3, true};

    book.addLimitOrder(buyOrderId2);
    book.addLimitOrder(buyOrderId3);
    trades = book.marketOrder(sellOrder);

    expect(!trades.empty(), "Trades is empty");
    expect(trades.size() == 2, "Trades size is not 2");

    // t1 is id3, because bids is sorted by greatest
    const Trade& t1 = trades.at(0);
    expect(t1.buyID == buyOrderId3.id, "Trade buyID is incorrect");
    expect(t1.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t1.price == buyOrderId3.price, "Trade price is incorrect");
    expect(t1.units == buyOrderId3.units, "Trade units is incorrect");

    const Trade& t2 = trades.at(1);
    expect(t2.buyID == buyOrderId2.id, "Trade buyID is incorrect");
    expect(t2.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t2.price == buyOrderId2.price, "Trade price is incorrect");
    expect(t2.units == buyOrderId2.units, "Trade units is incorrect");

    expect(!book.bestAsk().has_value(), "Best Ask is not empty");
    expect(!book.bestBid().has_value(), "Best Bid is not empty");
    expect(!book.hasOrder(sellOrder.id), "Book has Sell order");
    expect(!book.hasOrder(buyOrderId2.id), "Book has Sell order 1");
    expect(!book.hasOrder(buyOrderId3.id), "Book has Buy order 2");
}

void testMarketBuyPartiallyFilled() {
    auto [book, trades] = setup();
    Order sellOrder = {1, randInt(1000, 10000), 8, false};
    Order buyOrder = {2, 0, 10, true};

    book.addLimitOrder(sellOrder);
    trades = book.marketOrder(buyOrder);

    expect(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == sellOrder.price, "Trade price is incorrect");
    expect(t.units == sellOrder.units, "Trade units is incorrect");

    expect(!book.bestAsk().has_value(), "Best Ask is not empty");
    expect(!book.bestBid().has_value(), "Best Bid is not empty");
    expect(!book.hasOrder(sellOrder.id), "Book has Sell order");
    expect(!book.hasOrder(buyOrder.id), "Book has Buy order");
}

void testMarketSellPartiallyFilled() {
    auto [book, trades] = setup();
    Order sellOrder = {1, 0, 10, false};
    Order buyOrder = {2, randInt(1000, 10000), 8, true};

    book.addLimitOrder(buyOrder);
    trades = book.marketOrder(sellOrder);

    expect(!trades.empty(), "Trades is empty");

    const Trade& t = trades.at(0);
    expect(t.buyID == buyOrder.id, "Trade buyID is incorrect");
    expect(t.sellID == sellOrder.id, "Trade sellID is incorrect");
    expect(t.price == buyOrder.price, "Trade price is incorrect");
    expect(t.units == buyOrder.units, "Trade units is incorrect");

    expect(!book.bestBid().has_value(), "Best Bid is not empty");
    expect(!book.bestAsk().has_value(), "Best Ask is not empty");
    expect(!book.hasOrder(sellOrder.id), "Book has Sell order");
    expect(!book.hasOrder(buyOrder.id), "Book has Buy order");
}

void testMarketBuyEmptyBook() {
    auto [book, trades] = setup();
    Order buyOrder = {2, 0, 10, true};

    trades = book.marketOrder(buyOrder);

    expect(trades.empty(), "Trades is not empty");
    expect(!book.bestBid().has_value(), "Best Bid is not empty");
    expect(!book.hasOrder(buyOrder.id), "Book has Buy order");
}

void testMarketSellEmptyBook() {
    auto [book, trades] = setup();
    Order sellOrder = {2, 0, 10, false};

    trades = book.marketOrder(sellOrder);

    expect(trades.empty(), "Trades is not empty");
    expect(!book.bestAsk().has_value(), "Best Ask is not empty");
    expect(!book.hasOrder(sellOrder.id), "Book has Sell order");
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

    testMarketBuyFullyFilled();
    testMarketSellFullyFilled();
    testMarketBuySweepsPriceLevels();
    testMarketSellSweepsPriceLevels();
    testMarketBuyPartiallyFilled();
    testMarketSellPartiallyFilled();
    testMarketBuyEmptyBook();
    testMarketSellEmptyBook();


    return failure;
}

