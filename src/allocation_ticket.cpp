#include "assettrack.h"
#include <iostream>

// ------------------------------------------------------------
// AllocationLine (FIFO queue)
// ------------------------------------------------------------
void AllocationLine::submitRequest(const AllocationRequest& req) {
    requestQueue.push(req); // enqueue - newest goes to the back
}

void AllocationLine::processAll(AssetBalanceLedger& ledger) {
    std::cout << "  Processing " << requestQueue.size() << " allocation request(s) in FIFO order...\n";

    while (!requestQueue.empty()) {
        AllocationRequest req = requestQueue.front();
        requestQueue.pop(); // dequeue - process in submission order

        ClientAccount* acc = ledger.getAccount(req.accountId);
        if (!acc) {
            std::cout << "  [Skip] " << req.requestId << " - account " << req.accountId << " not found.\n";
            continue;
        }

        Transaction txn;
        txn.ticker = req.ticker;
        txn.type = "BUY";
        txn.quantity = 0; // amount-based allocation, quantity not tracked here
        txn.price = 0;
        txn.amount = req.amount;

        ledger.recordTransaction(req.accountId, txn);
        std::cout << "  [Done] " << req.requestId << " - allocated " << req.amount
                  << " to " << req.ticker << " for " << req.accountId << "\n";
    }
}

bool AllocationLine::empty() const {
    return requestQueue.empty();
}

// ------------------------------------------------------------
// TicketLookup (hash map)
// ------------------------------------------------------------
void TicketLookup::addAsset(const AssetDetails& asset) {
    catalog[asset.ticker] = asset; // O(1) average insert
}

AssetDetails* TicketLookup::lookup(const std::string& ticker) {
    auto it = catalog.find(ticker); // O(1) average lookup
    if (it == catalog.end()) return nullptr;
    return &(it->second);
}

void TicketLookup::printAsset(const std::string& ticker) const {
    auto it = catalog.find(ticker);
    if (it == catalog.end()) {
        std::cout << "  Ticker " << ticker << " not found in catalog.\n";
        return;
    }
    const AssetDetails& a = it->second;
    std::cout << "  Ticker   : " << a.ticker << "\n";
    std::cout << "  Company  : " << a.companyName << "\n";
    std::cout << "  Price    : " << a.currentPrice << "\n";
    std::cout << "  Sector   : " << a.sector << "\n";
    std::cout << "  Shares O/S: " << a.sharesOutstanding << "\n";
}

const std::unordered_map<std::string, AssetDetails>& TicketLookup::getCatalog() const {
    return catalog;
}
