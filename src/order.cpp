#include "order.h"

#include <ostream>
#include <stdexcept>

namespace lob {

Order::Order(const std::uint64_t order_id,
             const Side side,
             const double price,
             const std::uint32_t quantity,
             const std::uint64_t timestamp,
             const OrderType order_type)
    : order_id_(order_id),
      side_(side),
      price_(price),
      quantity_(quantity),
      timestamp_(timestamp),
      order_type_(order_type) {
    if (order_id_ == 0U) {
        throw std::invalid_argument("order_id must be non-zero");
    }
    if (quantity_ == 0U) {
        throw std::invalid_argument("quantity must be non-zero");
    }
    if (order_type_ == OrderType::LIMIT && price_ <= 0.0) {
        throw std::invalid_argument("limit order price must be positive");
    }
    if (order_type_ == OrderType::MARKET && price_ < 0.0) {
        throw std::invalid_argument("market order price cannot be negative");
    }
}

std::uint64_t Order::order_id() const noexcept { return order_id_; }
Side Order::side() const noexcept { return side_; }
double Order::price() const noexcept { return price_; }
std::uint32_t Order::quantity() const noexcept { return quantity_; }
std::uint64_t Order::timestamp() const noexcept { return timestamp_; }
OrderType Order::order_type() const noexcept { return order_type_; }

void Order::reduce_quantity(const std::uint32_t fill_qty) {
    if (fill_qty == 0U || fill_qty > quantity_) {
        throw std::invalid_argument("invalid fill quantity");
    }
    quantity_ -= fill_qty;
}

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << "Order{id=" << order.order_id() << ", side="
       << (order.side() == Side::BUY ? "BUY" : "SELL") << ", type="
       << (order.order_type() == OrderType::LIMIT ? "LIMIT" : "MARKET")
       << ", price=" << order.price() << ", qty=" << order.quantity()
       << ", ts=" << order.timestamp() << "}";
    return os;
}

}  // namespace lob
