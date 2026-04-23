#include <bits/stdc++.h>
using namespace std;

// Fast unsigned 32-bit LCG (mod 2^32)
static inline uint32_t lcg_next(uint32_t &state) {
    state = state * 1664525u + 1013904223u; // wraps mod 2^32 automatically
    return state;
}

// Convert signed 128-bit to string
static inline string to_string_i128(__int128 v) {
    if (v == 0) return "0";
    bool neg = v < 0;
    unsigned __int128 uv = neg ? (unsigned __int128)(-v) : (unsigned __int128)v;
    char buf[64];
    int p = 0;
    while (uv > 0) {
        unsigned __int128 q = uv / 10;
        unsigned int digit = (unsigned int)(uv - q * 10);
        buf[p++] = char('0' + digit);
        uv = q;
    }
    string s;
    s.reserve(p + (neg ? 1 : 0));
    if (neg) s.push_back('-');
    while (p--) s.push_back(buf[p]);
    return s;
}

// Kadane's algorithm streaming over generated values
static inline __int128 max_subarray_sum_streaming(int n, uint32_t seed, long long min_val, long long max_val) {
    // Range length as unsigned 64-bit; Python semantics use arbitrary precision, but here 64-bit is plenty.
    unsigned long long range_len;
    {
        __int128 diff = (__int128)max_val - (__int128)min_val + 1;
        if (diff <= 0) range_len = 0; // Shouldn't happen with valid input
        else if (diff > (__int128)numeric_limits<unsigned long long>::max()) range_len = numeric_limits<unsigned long long>::max();
        else range_len = (unsigned long long)diff;
    }

    __int128 best = LLONG_MIN;
    __int128 cur = 0;
    bool init = false;

    uint32_t state = seed;
    if (range_len == 0) return best; // degenerate

    const bool small_range = (range_len <= 0xFFFFFFFFULL);

    for (int i = 0; i < n; ++i) {
        uint32_t r = lcg_next(state);
        unsigned long long modded = small_range ? (unsigned long long)(r % (uint32_t)range_len) : (unsigned long long)r;
        __int128 x = (__int128)min_val + (long long)modded;

        if (!init) {
            cur = x;
            best = x;
            init = true;
        } else {
            __int128 t = cur + x;
            cur = (t > x) ? t : x;
            if (cur > best) best = cur;
        }
    }
    return best;
}

static inline __int128 total_max_subarray_sum(int n, uint32_t initial_seed, long long min_val, long long max_val) {
    __int128 total = 0;
    uint32_t state = initial_seed;
    for (int k = 0; k < 20; ++k) {
        uint32_t seed = lcg_next(state);
        total += max_subarray_sum_streaming(n, seed, min_val, max_val);
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Parameters
    const int n = 10000;
    const uint32_t initial_seed = 42u;
    const long long min_val = -10;
    const long long max_val = 10;

    auto t0 = chrono::high_resolution_clock::now();
    __int128 result = total_max_subarray_sum(n, initial_seed, min_val, max_val);
    auto t1 = chrono::high_resolution_clock::now();

    double seconds = chrono::duration<double>(t1 - t0).count();

    cout << "Total Maximum Subarray Sum (20 runs): " << to_string_i128(result) << "\n";
    cout.setf(std::ios::fixed); cout << setprecision(6);
    cout << "Execution Time: " << seconds << " seconds\n";

    return 0;
}