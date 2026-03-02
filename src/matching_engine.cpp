#include "matching_engine.h"

#include <algorithm>
#include <ostream>

namespace lob {

std::vector<Trade> MatchingEngine::submit_order(Order incoming_order) {
    std::vector<Trade> trades;

    auto can_cross = [&]() -> bool {
        const auto best_bid = order_book_.get_best_bid();
        const auto best_ask = order_book_.get_best_ask();

        if (incoming_order.side() == Side::BUY) {
            if (!best_ask.has_value()) {
                return false;
            }
            if (incoming_order.order_type() == OrderType::MARKET) {
                return true;
            }
            return incoming_order.price() >= *best_ask;
        }

        if (!best_bid.has_value()) {
            return false;
        }
        if (incoming_order.order_type() == OrderType::MARKET) {
            return true;
        }
        return incoming_order.price() <= *best_bid;
    };

    while (incoming_order.quantity() > 0U && can_cross()) {
        Order* resting = incoming_order.side() == Side::BUY ? order_book_.best_ask_order() : order_book_.best_bid_order();
        if (resting == nullptr) {
            break;
        }

        const std::uint32_t fill_qty = std::min(incoming_order.quantity(), resting->quantity());
        const double trade_price = resting->price();

        incoming_order.reduce_quantity(fill_qty);
        resting->reduce_quantity(fill_qty);

        if (incoming_order.side() == Side::BUY) {
            trades.emplace_back(incoming_order.order_id(), resting->order_id(), trade_price, fill_qty, incoming_order.timestamp());
            order_book_.remove_best_ask_if_filled();
        } else {
            trades.emplace_back(resting->order_id(), incoming_order.order_id(), trade_price, fill_qty, incoming_order.timestamp());
            order_book_.remove_best_bid_if_filled();
        }
    }

    if (incoming_order.quantity() > 0U && incoming_order.order_type() == OrderType::LIMIT) {
        order_book_.add_limit_order(incoming_order);
    }

    trade_history_.insert(trade_history_.end(), trades.begin(), trades.end());
    return trades;
}

bool MatchingEngine::cancel_order(const std::uint64_t order_id) { return order_book_.cancel_order(order_id); }

void MatchingEngine::print_trade_history(std::ostream& os) const {
    os << "=== TRADE HISTORY ===\n";
    for (const auto& trade : trade_history_) {
        os << trade << '\n';
    }
}

Metrics MatchingEngine::compute_basic_metrics() const {
    Metrics metrics{};
    double notional = 0.0;

    for (const auto& trade : trade_history_) {
        metrics.total_volume_traded += trade.quantity();
        notional += trade.price() * static_cast<double>(trade.quantity());
    }

    if (metrics.total_volume_traded > 0U) {
        metrics.average_trade_price = notional / static_cast<double>(metrics.total_volume_traded);
    }

    const auto bid = order_book_.get_best_bid();
    const auto ask = order_book_.get_best_ask();
    if (bid.has_value() && ask.has_value()) {
        metrics.bid_ask_spread = *ask - *bid;
    }

    return metrics;
}

const std::vector<Trade>& MatchingEngine::trade_history() const noexcept { return trade_history_; }
const OrderBook& MatchingEngine::order_book() const noexcept { return order_book_; }

}  // namespace lob
