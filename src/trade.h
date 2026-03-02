#pragma once

#include <cstdint>
#include <iosfwd>

namespace lob {

class Trade {
public:
    Trade(std::uint64_t buy_order_id,
          std::uint64_t sell_order_id,
          double price,
          std::uint32_t quantity,
          std::uint64_t timestamp);

    [[nodiscard]] std::uint64_t buy_order_id() const noexcept;
    [[nodiscard]] std::uint64_t sell_order_id() const noexcept;
    [[nodiscard]] double price() const noexcept;
    [[nodiscard]] std::uint32_t quantity() const noexcept;
    [[nodiscard]] std::uint64_t timestamp() const noexcept;

private:
    std::uint64_t buy_order_id_;
    std::uint64_t sell_order_id_;
    double price_;
    std::uint32_t quantity_;
    std::uint64_t timestamp_;
};

std::ostream& operator<<(std::ostream& os, const Trade& trade);

}  // namespace lob
