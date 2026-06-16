#include "assettrack.h"

// ------------------------------------------------------------
// AccountSorter - merge sort on totalCapital(), descending
// ------------------------------------------------------------

std::vector<ClientAccount> AccountSorter::sortByCapital(AssetBalanceLedger& ledger) {
    std::vector<ClientAccount> accs;
    accs.reserve(ledger.getAllAccounts().size());

    for (auto& pair : ledger.getAllAccounts()) {
        accs.push_back(pair.second);
    }

    if (!accs.empty()) {
        mergeSort(accs, 0, static_cast<int>(accs.size()) - 1);
    }
    return accs;
}

void AccountSorter::mergeSort(std::vector<ClientAccount>& accs, int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSort(accs, left, mid);
    mergeSort(accs, mid + 1, right);
    merge(accs, left, mid, right);
}

void AccountSorter::merge(std::vector<ClientAccount>& accs, int left, int mid, int right) {
    std::vector<ClientAccount> leftPart(accs.begin() + left, accs.begin() + mid + 1);
    std::vector<ClientAccount> rightPart(accs.begin() + mid + 1, accs.begin() + right + 1);

    size_t i = 0, j = 0;
    int k = left;

    // Merge while comparing total capital, highest first (descending order)
    while (i < leftPart.size() && j < rightPart.size()) {
        if (leftPart[i].totalCapital() >= rightPart[j].totalCapital()) {
            accs[k++] = leftPart[i++];
        } else {
            accs[k++] = rightPart[j++];
        }
    }
    while (i < leftPart.size()) accs[k++] = leftPart[i++];
    while (j < rightPart.size()) accs[k++] = rightPart[j++];
}
