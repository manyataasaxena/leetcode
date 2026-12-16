#include <cstdint>

using namespace std;

class Solution {
public:
    int reverseBits(int n) {
        uint32_t x = static_cast<uint32_t>(n);
        
        // 1. Swap 16-bit halves
        x = (x >> 16) | (x << 16);
        // 2. Swap 8-bit bytes
        x = ((x & 0xFF00FF00u) >> 8) | ((x & 0x00FF00FFu) << 8);
        // 3. Swap 4-bit nibbles
        x = ((x & 0xF0F0F0F0u) >> 4) | ((x & 0x0F0F0F0Fu) << 4);
        // 4. Swap 2-bit pairs
        x = ((x & 0xCCCCCCCCu) >> 2) | ((x & 0x33333333u) << 2);
        // 5. Swap adjacent single bits
        x = ((x & 0xAAAAAAAAu) >> 1) | ((x & 0x55555555u) << 1);
        
        return static_cast<int>(x);
    }
};