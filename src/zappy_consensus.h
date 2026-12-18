#ifndef ZAPPYCOIN_CONSENSUS_H
#define ZAPPYCOIN_CONSENSUS_H

#include <cstdint>
#include "zappy_chainparams.h"

namespace zappycoin {

struct BlockHeaderPreview {
    int32_t version;
    uint32_t timestamp;
    uint32_t bits;
    uint32_t nonce;
};

inline uint64_t GetBlockSubsidy(uint32_t height, const NetworkParams& params) {
    uint32_t halvings = height / params.halving_interval_blocks;
    if (halvings >= 64) {
        return 0;
    }
    uint64_t subsidy = params.initial_reward_coins * params.coin_unit;
    return subsidy >> halvings;
}

} // namespace zappycoin

#endif // ZAPPYCOIN_CONSENSUS_H
