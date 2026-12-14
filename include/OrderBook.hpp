#ifndef ORDER_BOOK_HPP
#define ORDER_BOOK_HPP

#include "Types.hpp"
#include "Order.hpp"
#include "Trade.hpp"
#include "PriceLevel.hpp"
#include <map>
#include <unordered_map>
#include <vector>
#if defined(__has_include) && __has_include(<optional>)
#include <optional>
namespace lob {
template <typename T>
using Optional = std::optional<T>;
} // namespace lob
#elif defined(__has_include) && __has_include(<experimental/optional>)
#include <experimental/optional>
namespace lob {
template <typename T>
using Optional = std::experimental::optional<T>;
} // namespace lob
#else
#error "No <optional> or <experimental/optional> header available"
#endif
#include <memory>

namespace lob {

struct OrderEntry {
    Price price;
    Side side;
    PriceLevel::OrderIterator iterator;
};

class OrderBook {
private:
    // Bids sorted in descending order (highest price first)
    std::map<Price, PriceLevel, std::greater<Price>> bids_;

    // Asks sorted in ascending order (lowest price first)
    std::map<Price, PriceLevel, std::less<Price>> asks_;

    // Fast O(1) order lookup by OrderId
    std::unordered_map<OrderId, OrderEntry> orderMap_;

    // Helper matching functions
    std::vector<Trade> matchBuyOrder(Order order);
    std::vector<Trade> matchSellOrder(Order order);

public:
    OrderBook() = default;

    // Core Order API
    std::vector<Trade> addOrder(Order order);
    bool cancelOrder(OrderId orderId);
    bool modifyQuantity(OrderId orderId, Quantity newQuantity);

    // Queries
    Optional<Price> getBestBid() const;
    Optional<Price> getBestAsk() const;
    Optional<Price> getSpread() const;
    Quantity getVolumeAtPrice(Side side, Price price) const;
    size_t getOrderCount() const { return orderMap_.size(); }
    bool containsOrder(OrderId orderId) const { return orderMap_.find(orderId) != orderMap_.end(); }

    // Visualization
    void printBook(size_t depth = 5) const;
};

} // namespace lob

#endif // ORDER_BOOK_HPP
