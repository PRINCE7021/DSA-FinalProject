#include "assettrack.h"
#include <limits>

// ------------------------------------------------------------
// DiversificationIndex - greedy allocation suggestion
//
// Idea: group current holdings by sector, find the sector with the
// LEAST invested amount (the most "under-represented" sector), then
// suggest the cheapest asset from that sector for the new capital.
// This greedily improves diversification one step at a time.
// ------------------------------------------------------------
std::string DiversificationIndex::suggestAllocation(
    const std::unordered_map<std::string, double>& currentHoldings,
    const TicketLookup& catalog,
    double newCapital) {

    // Step 1: total invested per sector
    std::unordered_map<std::string, double> sectorTotals;

    for (const auto& holding : currentHoldings) {
        const std::string& ticker = holding.first;
        double investedAmount = holding.second;

        // find this ticker's sector via the catalog (hash lookup)
        for (const auto& entry : catalog.getCatalog()) {
            if (entry.first == ticker) {
                sectorTotals[entry.second.sector] += investedAmount;
                break;
            }
        }
    }

    // Step 2: make sure every sector that exists in the catalog is considered,
    // even ones with zero current investment (those are the most under-represented)
    for (const auto& entry : catalog.getCatalog()) {
        if (sectorTotals.find(entry.second.sector) == sectorTotals.end()) {
            sectorTotals[entry.second.sector] = 0.0;
        }
    }

    // Step 3: greedily pick the sector with the lowest current allocation
    std::string targetSector;
    double lowestTotal = std::numeric_limits<double>::infinity();

    for (const auto& sec : sectorTotals) {
        if (sec.second < lowestTotal) {
            lowestTotal = sec.second;
            targetSector = sec.first;
        }
    }

    // Step 4: from the target sector, pick the cheapest asset
    // (so the new capital can buy meaningful exposure)
    std::string bestTicker;
    double lowestPrice = std::numeric_limits<double>::infinity();

    for (const auto& entry : catalog.getCatalog()) {
        if (entry.second.sector == targetSector && entry.second.currentPrice < lowestPrice) {
            lowestPrice = entry.second.currentPrice;
            bestTicker = entry.first;
        }
    }

    if (bestTicker.empty()) {
        return "NONE"; // catalog empty / no match
    }

    return bestTicker;
}
