#ifndef ZAPPYCOIN_CHAINPARAMS_H
#define ZAPPYCOIN_CHAINPARAMS_H

#include <cstdint>
#include <array>

namespace zappycoin {

struct NetworkParams {
    const char* name;
    const char* ticker;
    std::array<uint8_t, 4> magic_bytes;
    uint16_t p2p_port;
    uint16_t rpc_port;
    uint64_t coin_unit;
    uint64_t initial_reward_coins;
    uint32_t halving_interval_blocks;
    uint32_t target_spacing_seconds;
    uint32_t difficulty_adjustment_blocks;
};

// Local testing (Regtest)
inline constexpr NetworkParams ZAPPY_REGTEST_PARAMS{
    "ZappyCoin-Regtest",
    "ZAPPY",
    {0x5A, 0x41, 0x50, 0x59},
    29444,
    29443,
    100000000ULL,
    50,
    210000,
    10,
    1
};

// Testnet (60 seconds / 1 minute per block)
inline constexpr NetworkParams ZAPPY_TESTNET_PARAMS{
    "ZappyCoin-Testnet",
    "ZAPPY",
    {0x5A, 0x54, 0x50, 0x59},
    29333,
    29332,
    100000000ULL,
    50,
    210000,
    60,
    36
};

// Mainnet draft (60 seconds / 1 minute per block)
inline constexpr NetworkParams ZAPPY_MAINNET_PARAMS{
    "ZappyCoin-Mainnet",
    "ZAPPY",
    {0x5A, 0x4D, 0x50, 0x59},
    29222,
    29221,
    100000000ULL,
    50,
    210000,
    60,
    120
};

} // namespace zappycoin

#endif
