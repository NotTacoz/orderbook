#include <iostream>
#include <list>
#include <map>
#include <vector>
#include <unordered_map>
#include <cassert>

using OrderId = uint64_t;
using Price = uint64_t;
using Volume = uint64_t;
enum class Side { Bid, Ask };

struct Order {
  OrderId orderId;
  Price price;
  Volume volume;
  Side side;
};

class OrderBook {
public:
  void addOrder(const Order& order);
  void modifyOrder(OrderId id, Volume newVolume);
  void cancelOrder(OrderId id);

  Price getBestBid() const;
  Price getBestAsk() const;
  Price getSpread() const;
  Volume getVolumeAt(Price price) const;

private:
  std::map<Price, std::list<Order>, std::greater<Price>> bids;
  std::map<Price, std::list<Order>, std::less<Price>> asks;

  std::unordered_map<OrderId, std::list<Order>::iterator> orderLookup;
};

Price OrderBook::getBestBid() const {
  if (bids.empty()) return 0;

  return bids.begin()->first; // the first value of the start (highest) bid
}

Price OrderBook::getBestAsk() const {
  if (asks.empty()) return 0;

  return asks.begin()->first; // the first value of the start (highest) ask
}

Price OrderBook::getSpread() const {
  if (asks.empty() || bids.empty()) return 0;

  return (asks.begin()->first - bids.begin()->first);
}

Volume OrderBook::getVolumeAt(Price price) const {
  Volume totalVolume = 0;

  auto itBids = bids.find(price);
  if (itBids != bids.end()) {
    for (const auto& order : itBids->second) {
      totalVolume+=order.volume;
    }
  }

  auto itAsks = asks.find(price);
  if (itAsks != asks.end()) {
    for (const auto& order : itAsks->second) {
      totalVolume+=order.volume;
    }
  }

  return totalVolume;
}

void OrderBook::addOrder(const Order& order) {
  if (order.side == Side::Bid) {
    auto& list = bids[order.price];
    list.push_back(order);
    auto it = std::prev(list.end());
    orderLookup[order.orderId] = it;
  } else {
    auto& list = asks[order.price];
    list.push_back(order);
    auto it = std::prev(list.end());
    orderLookup[order.orderId] = it;
  }
};


void OrderBook::cancelOrder(OrderId id) {
  if (orderLookup.find(id) == orderLookup.end()) return;

  auto& details = orderLookup[id];

  if (details->side == Side::Bid) {
    bids[details->price].erase(details);
    auto& list = bids[details->price];
    if (list.empty()) bids.erase(details->price);
  } else {
    asks[details->price].erase(details);
    auto& list = asks[details->price];
    if (list.empty()) asks.erase(details->price);
  }

  orderLookup.erase(id);
}

int main(void) {
  OrderBook book;
  
  // add order
  book.addOrder({1, 100, 10, Side::Bid});
  book.addOrder({2, 101, 10, Side::Ask});
  book.addOrder({3, 99, 10, Side::Bid});
  book.addOrder({4, 200, 5, Side::Ask});
  book.cancelOrder(7);

  assert(book.getBestBid() == 100);
  assert(book.getVolumeAt(100) == 10);

  std::cout << "" << book.getSpread() << '\n';

  book.cancelOrder(1);

  std::cout << "All tests passed!" << '\n';

  return 0;
}
