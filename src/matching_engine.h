#pragma once

#include <cstdint>
#include <iosfwd>
#include <optional>
#include <vector>

#include "order.h"
#include "order_book.h"
#include "trade.h"

namespace lob {

struct Metrics {
    std::uint64_t total_volume_traded{0};
    double average_trade_price{0.0};
    std::optional<double> bid_ask_spread;
};

class MatchingEngine {
public:
    std::vector<Trade> submit_order(Order order);
    bool cancel_order(std::uint64_t order_id);

    void print_trade_history(std::ostream& os) const;
    [[nodiscard]] Metrics compute_basic_metrics() const;

    [[nodiscard]] const std::vector<Trade>& trade_history() const noexcept;
    [[nodiscard]] const OrderBook& order_book() const noexcept;

private:
    OrderBook order_book_;
    std::vector<Trade> trade_history_;
};

}  // namespace lob
