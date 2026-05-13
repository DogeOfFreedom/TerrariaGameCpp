#include "hashpair.h"
#include <cstdint>

uint64_t hash_pair(uint64_t n1, uint64_t n2) {
    // Combine using a Cantor pairing + mixing approach
    uint64_t combined = ((n1 + n2) * (n1 + n2 + 1) / 2) + n2;

    // Murmur-inspired finalizer mix
    combined ^= combined >> 33;
    combined *= 0xff51afd7ed558ccdULL;
    combined ^= combined >> 33;
    combined *= 0xc4ceb9fe1a85ec53ULL;
    combined ^= combined >> 33;

    return combined;
}