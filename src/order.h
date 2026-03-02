#pragma once

#include <cstdint>
#include <iosfwd>

namespace lob {

enum class Side { BUY, SELL };

enum class OrderType { LIMIT, MARKET };

class Order {
public:
    Order(std::uint64_t order_id,
          Side side,
          double price,
          std::uint32_t quantity,
          std::uint64_t timestamp,
          OrderType order_type);

    [[nodiscard]] std::uint64_t order_id() const noexcept;
    [[nodiscard]] Side side() const noexcept;
    [[nodiscard]] double price() const noexcept;
    [[nodiscard]] std::uint32_t quantity() const noexcept;
    [[nodiscard]] std::uint64_t timestamp() const noexcept;
    [[nodiscard]] OrderType order_type() const noexcept;

    void reduce_quantity(std::uint32_t fill_qty);

private:
    std::uint64_t order_id_;
    Side side_;
    double price_;
    std::uint32_t quantity_;
    std::uint64_t timestamp_;
    OrderType order_type_;
};

std::ostream& operator<<(std::ostream& os, const Order& order);

}  // namespace lob
