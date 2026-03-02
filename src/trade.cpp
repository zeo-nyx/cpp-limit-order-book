#include "trade.h"

#include <ostream>
#include <stdexcept>

namespace lob {

Trade::Trade(const std::uint64_t buy_order_id,
             const std::uint64_t sell_order_id,
             const double price,
             const std::uint32_t quantity,
             const std::uint64_t timestamp)
    : buy_order_id_(buy_order_id),
      sell_order_id_(sell_order_id),
      price_(price),
      quantity_(quantity),
      timestamp_(timestamp) {
    if (buy_order_id_ == 0U || sell_order_id_ == 0U) {
        throw std::invalid_argument("trade order ids must be non-zero");
    }
    if (price_ <= 0.0) {
        throw std::invalid_argument("trade price must be positive");
    }
    if (quantity_ == 0U) {
        throw std::invalid_argument("trade quantity must be non-zero");
    }
}

std::uint64_t Trade::buy_order_id() const noexcept { return buy_order_id_; }
std::uint64_t Trade::sell_order_id() const noexcept { return sell_order_id_; }
double Trade::price() const noexcept { return price_; }
std::uint32_t Trade::quantity() const noexcept { return quantity_; }
std::uint64_t Trade::timestamp() const noexcept { return timestamp_; }

std::ostream& operator<<(std::ostream& os, const Trade& trade) {
    os << "Trade{buy=" << trade.buy_order_id() << ", sell=" << trade.sell_order_id()
       << ", price=" << trade.price() << ", qty=" << trade.quantity()
       << ", ts=" << trade.timestamp() << "}";
    return os;
}

}  // namespace lob
