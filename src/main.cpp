#include <iostream>
#include "zappy_chainparams.h"
#include "zappy_consensus.h"

int main() {
    zappycoin::NetworkParams testnetParams;
    testnetParams.halving_interval_blocks = 210000;
    testnetParams.initial_reward_coins = 50;
    testnetParams.coin_unit = 100000000ULL;

    std::cout << "ZappyCoin node initialized." << std::endl;
    std::cout << "Block 0 subsidy: "
              << zappycoin::GetBlockSubsidy(0, testnetParams) << std::endl;
    return 0;
}
