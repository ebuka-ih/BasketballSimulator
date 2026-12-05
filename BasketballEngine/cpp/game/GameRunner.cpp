//
// Created by william on 12/3/2026.
//

#include "GameRunner.h"

#include "PlayerActions.h"
#include "../registrar/GameRegistry.h"
using namespace std;

bool GameRunner::startGame(const int gameId) {
    lock_guard lock(gamesMutex);
    Game* game = registry.getGame(gameId);

    if (game == nullptr) {
        return false;
    }
    if (!game->start()) {
        return false;
    }
    active.push_back(game);
    if (!running.exchange(true)) {
        simulationThread = thread(&GameRunner::run, this);
    }
    return true;
}
void GameRunner::stop() {
    running = false;
    if (simulationThread.joinable()) {
        simulationThread.join();
    }
}
GameRunner::~GameRunner() {
    stop();
}


void GameRunner::run() {
    using namespace chrono;
    constexpr auto interval = milliseconds(10);
    auto nextTick = steady_clock::now();

    while (running.load()) {
        nextTick += interval;
        vector<Game*> games;
        {
            lock_guard lock(gamesMutex);
            games = active;
        }
        for (Game* game : games) {
            if (game == nullptr || game->isFinished()) {
                continue;
            }
            game->tick();
        }
        {
            lock_guard lock(gamesMutex);
            erase_if(active, [](const Game* game) {
                return game == nullptr || game->isFinished();
            });
        }
        this_thread::sleep_until(nextTick);
    }
}
