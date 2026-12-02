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

    // test 1 - fully filled.
    Book book1;
    Order order1 = {1, 10000, 5, false};
    Order order2 = {2, 10000, 5, true};
    std::vector<Trade> trades1 = book1.addLimitOrder(order1);
    trades1 = book1.addLimitOrder(order2);

    checkHelper(!trades1.empty(), "Trades is not empty");
    checkHelper(!book1.bestBid().has_value(), "All bids are filled");
    checkHelper(!book1.hasOrder(order1.id), "ID found");
    
    // test 2 - partially filled, resting a sell.
    Book book2;
    Order order3 = {3, 10000, 10, false};
    Order order4 = {4, 10000, 8, true};

    std::vector<Trade> trades2 = book2.addLimitOrder(order3);
    trades2 = book2.addLimitOrder(order4);

    checkHelper(!trades2.empty(), "Trades is not empty");
    checkHelper(book2.bestAsk().has_value() 
                && book2.bestAsk().value() == order4.price,
                "Price does not eq price");
    checkHelper(book2.hasOrder(order3.id), "No ID");

    // test 3 - partially filled, resting a buy.
    Book book3;
    Order order5 = {5, 10000, 10, true};
    Order order6 = {6, 10000, 6, false};

    std::vector<Trade> trades3 = book3.addLimitOrder(order5);
    trades3 = book3.addLimitOrder(order6);

    checkHelper(!trades3.empty(), "Trades is not empty");
    checkHelper(book3.bestBid().has_value() && book3.bestBid().value() == order6.price, "Price does not eq price");
    checkHelper(book3.hasOrder(order5.id), "No ID");

    // test 4 - incoming order larger than resting order.
    Book book4; 
    Order order7 = {7, 10000, 6, false};
    Order order8 = {8, 10000, 10, true}; 

    book4.addLimitOrder(order7);
    std::vector<Trade> trades4 = book4.addLimitOrder(order8);

    checkHelper(!trades4.empty(), "Trades is not empty");
    checkHelper(book4.bestBid().has_value() && book4.bestBid().value() == order8.price, "Price does not eq price");
    checkHelper(book4.hasOrder(order8.id), "No ID");

    // test5 - testing cancel function.
    Book book5;
    Order order9 = {9, 10000, 10, true};
    Order order10 ={10, 11000, 6, false};

    book5.addLimitOrder(order9);
    book5.addLimitOrder(order10);

    book5.cancel(order9.id);
    book5.cancel(order10.id);

    checkHelper(!book5.hasOrder(order9.id),  "Has ID");
    checkHelper(!book5.hasOrder(order10.id), "Has ID");

    return failure;
}
