#pragma once

#include <cstdint>
#include <deque>
#include <iosfwd>
#include <map>
#include <optional>

#include "order.h"

namespace lob {

class OrderBook {
public:
    void add_limit_order(const Order& order);
    void print_book(std::ostream& os) const;

    [[nodiscard]] std::optional<double> get_best_bid() const;
    [[nodiscard]] std::optional<double> get_best_ask() const;

    [[nodiscard]] Order* best_bid_order();
    [[nodiscard]] Order* best_ask_order();
    void remove_best_bid_if_filled();
    void remove_best_ask_if_filled();
    bool cancel_order(std::uint64_t order_id);

private:
    std::map<double, std::deque<Order>, std::greater<>> bids_;
    std::map<double, std::deque<Order>, std::less<>> asks_;
};

}  // namespace lob
