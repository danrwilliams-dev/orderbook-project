#include <iostream>
#include <orderbook/Order.hpp>
#include <algorithm>

void matchingLogic(Order& order1, Order& order2) {
    if (order1.isBuy != order2.isBuy) {
        if (order1.isBuy == true && order1.price >= order2.price) {
            int tradedUnits = std::min(order1.units, order2.units);
            order1.units -= tradedUnits;
            order2.units -= tradedUnits;
            if (order1.units == 0) {
                // delete order1
            }
            if (order2.units == 0) {
                // delete order2
            }
        }
        else if (order2.isBuy == true && order2.price >= order1.price) {
            int min = std::min(order1.units, order2.units);
            order1.units = order1.units - min;
            order2.units = order2.units - min;
            if (order1.units == 0) {
                // delete order1
            }
            if (order2.units == 0) {
                // delete order2
            }
            }
        
        }
    }

int main() {
    Order order1{1, 10000, 5, true};
    Order order2{2, 9900, 4, false};

    matchingLogic(order1, order2);

    std::cout << order1.units << '\n';
    std::cout << order2.units << '\n';
}


