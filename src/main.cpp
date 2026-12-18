#include <iostream>
#include <string>
#include "zappy_chainparams.h"
#include "zappy_consensus.h"

int main(int argc, char* argv[]) {
    zappycoin::NetworkParams testnetParams;
    testnetParams.halving_interval_blocks = 210000;
    testnetParams.initial_reward_coins = 50;
    testnetParams.coin_unit = 100000000ULL;

    const int p2pPort = 29333;
    const int rpcPort = 29332;

    if (argc > 1 && std::string(argv[1]) == "--rpc-info") {
        std::cout << "{\"network\":\"testnet\",\"p2p_port\":" << p2pPort
                  << ",\"rpc_port\":" << rpcPort
                  << ",\"block_0_subsidy\":" << zappycoin::GetBlockSubsidy(0, testnetParams)
                  << "}" << std::endl;
        return 0;
    }

    std::cout << "ZappyCoin node initialized." << std::endl;
    std::cout << "Block 0 subsidy: "
              << zappycoin::GetBlockSubsidy(0, testnetParams) << std::endl;
    std::cout << "P2P port: " << p2pPort << " | RPC port: " << rpcPort << std::endl;
    return 0;
}
