//
// Created by william on 12/3/2026.
//

#ifndef BASKETBALLENGINE_GAMERUNNER_H
#define BASKETBALLENGINE_GAMERUNNER_H
#include <mutex>
#include <thread>
#include <vector>

#include "Game.h"


class GameRegistry;

class GameRunner {
    std::thread simulationThread;
    std::atomic<bool> running{false};
    std::atomic<int> elapsed{0};
    std::mutex gamesMutex;
    std::vector<Game*> active;
    GameRegistry& registry;


    void run();

    public:
    explicit GameRunner(GameRegistry& registry) : registry(registry) {}
    bool startGame(int gameId);
    void stop();
    ~GameRunner();
};


#endif //BASKETBALLENGINE_GAMERUNNER_H