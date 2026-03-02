#include "order_book.h"

#include <ostream>
#include <stdexcept>

namespace lob {

void OrderBook::add_limit_order(const Order& order) {
    if (order.order_type() != OrderType::LIMIT) {
        throw std::invalid_argument("only limit orders can rest in the order book");
    }

    if (order.side() == Side::BUY) {
        bids_[order.price()].push_back(order);
    } else {
        asks_[order.price()].push_back(order);
    }
}

void OrderBook::print_book(std::ostream& os) const {
    os << "=== ASK BOOK (ascending) ===\n";
    for (const auto& [price, level] : asks_) {
        std::uint64_t total_qty = 0;
        for (const auto& order : level) {
            total_qty += order.quantity();
        }
        os << "Price " << price << " : " << level.size() << " orders, qty=" << total_qty << '\n';
    }

    os << "=== BID BOOK (descending) ===\n";
    for (const auto& [price, level] : bids_) {
        std::uint64_t total_qty = 0;
        for (const auto& order : level) {
            total_qty += order.quantity();
        }
        os << "Price " << price << " : " << level.size() << " orders, qty=" << total_qty << '\n';
    }
}

std::optional<double> OrderBook::get_best_bid() const {
    if (bids_.empty()) {
        return std::nullopt;
    }
    return bids_.begin()->first;
}

std::optional<double> OrderBook::get_best_ask() const {
    if (asks_.empty()) {
        return std::nullopt;
    }
    return asks_.begin()->first;
}

Order* OrderBook::best_bid_order() {
    if (bids_.empty() || bids_.begin()->second.empty()) {
        return nullptr;
    }
    return &bids_.begin()->second.front();
}

Order* OrderBook::best_ask_order() {
    if (asks_.empty() || asks_.begin()->second.empty()) {
        return nullptr;
    }
    return &asks_.begin()->second.front();
}

void OrderBook::remove_best_bid_if_filled() {
    if (bids_.empty()) {
        return;
    }

    auto it = bids_.begin();
    if (!it->second.empty() && it->second.front().quantity() == 0U) {
        it->second.pop_front();
        if (it->second.empty()) {
            bids_.erase(it);
        }
    }
}

void OrderBook::remove_best_ask_if_filled() {
    if (asks_.empty()) {
        return;
    }

    auto it = asks_.begin();
    if (!it->second.empty() && it->second.front().quantity() == 0U) {
        it->second.pop_front();
        if (it->second.empty()) {
            asks_.erase(it);
        }
    }
}


bool OrderBook::cancel_order(const std::uint64_t order_id) {
    auto erase_from_side = [order_id](auto& side_map) -> bool {
        for (auto level_it = side_map.begin(); level_it != side_map.end(); ++level_it) {
            auto& queue = level_it->second;
            for (auto order_it = queue.begin(); order_it != queue.end(); ++order_it) {
                if (order_it->order_id() == order_id) {
                    queue.erase(order_it);
                    if (queue.empty()) {
                        side_map.erase(level_it);
                    }
                    return true;
                }
            }
        }
        return false;
    };

    if (erase_from_side(bids_)) {
        return true;
    }
    return erase_from_side(asks_);
}

}  // namespace lob
