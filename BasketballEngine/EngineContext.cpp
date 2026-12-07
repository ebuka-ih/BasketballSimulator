#include "EngineContext.h"


#include <iostream>
#include <chrono>
#include <thread>

#include "cpp/game/Game.h"
#include "cpp/utils/TimeUtil.h"
#include "BasketballEngine.h"
#include "cpp/game/PlayerActions.h"
#include "cpp/loggers/ShotLogger.h"
#include "cpp/player/PlayerGenerator.h"
#include "cpp/sql/DatabaseManager.h"
#include "snapshots/GameSnapshot.h"

namespace {
    EngineContext engineLibrary;
}
using namespace std;
string convertQuarter(int seconds);


bool EngineContext::CreateBasketballEngine() {
    if (engine != nullptr) {
        return false;
    }
    try {
        engine = std::make_unique<BasketballEngine>();
        if (!engine->initialize()) {
            engine.reset();
            return false;
        }
        return true;
    } catch (std::exception& e) {
        return false;
    }
}
bool EngineContext::DestroyBasketballEngine() {
    if (engine == nullptr) {
        return false;

    }
    engine.reset();
    return true;
}

bool EngineContext::StartGame(const int gameId) const {
    if (engine == nullptr) {
        return false;
    }
    GameRunner& gameRunner = engine->getGameRunner();
    return gameRunner.startGame(gameId);
}
void EngineContext::hello() const {
    GameRegistry& registry = engine->getGameRegistry();
    auto home = Team(1);
    auto away = Team(2);
    const int g = registry.createGame(Game::GameType::REGULAR_SEASON, &home, &away);
    cout << "GAME INT ID: " << registry.getGame(0)->getId() << endl;

    /*
    cout << "DB INIT: " << success << endl;
    //game->getBall().setHolder(&p1);
    GameGrid& grid = game->getGrid();
    for (const std::array ratings = {0, 25, 50, 75, 80, 85, 90, 95, 100}; const int rating : ratings) {
        int shooting = rating;
        int consistency = rating;
        auto p1 = Player(Player::Position::C);
        auto p2 = Player(Player::Position::PF);
        auto p3 = Player(Player::Position::SF);
        auto p4 = Player(Player::Position::PG);
        auto p5 = Player(Player::Position::SG);

        p1.getAttributes().setConsistency(consistency);
        p1.getAttributes().setFinishing(shooting);
        p1.getAttributes().setMidrange(shooting);
        p1.getAttributes().setThreePoint(shooting);
        p1.getAttributes().setFourPoint(shooting);

        p2.getAttributes().setConsistency(consistency);
        p2.getAttributes().setFinishing(shooting);
        p2.getAttributes().setMidrange(shooting);
        p2.getAttributes().setThreePoint(shooting);
        p2.getAttributes().setFourPoint(shooting);

        p3.getAttributes().setConsistency(consistency);
        p3.getAttributes().setFinishing(shooting);
        p3.getAttributes().setMidrange(shooting);
        p3.getAttributes().setThreePoint(shooting);
        p3.getAttributes().setFourPoint(shooting);

        p4.getAttributes().setConsistency(consistency);
        p4.getAttributes().setFinishing(shooting);
        p4.getAttributes().setMidrange(shooting);
        p4.getAttributes().setThreePoint(shooting);
        p4.getAttributes().setFourPoint(shooting);

        p5.getAttributes().setConsistency(consistency);
        p5.getAttributes().setFinishing(shooting);
        p5.getAttributes().setMidrange(shooting);
        p5.getAttributes().setThreePoint(shooting);
        p5.getAttributes().setFourPoint(shooting);


        grid.setCoordinate(p1, Coordinate(51, 25));
        grid.setCoordinate(p2, Coordinate(41, 25));
        grid.setCoordinate(p3, Coordinate(31, 25));
        grid.setCoordinate(p4, Coordinate(21, 25));
        grid.setCoordinate(p5, Coordinate(11, 25));

        home.addPlayer(p1);
        home.addPlayer(p2);
        home.addPlayer(p3);
        home.addPlayer(p4);
        home.addPlayer(p5);
    }

    auto p6 = Player(Player::Position::C);
    auto p7 = Player(Player::Position::PF);
    auto p8 = Player(Player::Position::SF);
    auto p9 = Player(Player::Position::PG);
    auto p10 = Player(Player::Position::SG);
    away.addPlayer(p6);
    away.addPlayer(p7);
    away.addPlayer(p8);
    away.addPlayer(p9);
    away.addPlayer(p10);
    for (int i = 0; i < 100; i++) {
        unique_ptr<Player> pl = PlayerGenerator::generatePlayer(PlayerGenerator::generateRandomPosition());
        cout << pl->getId() << " " << pl->getPositionName() << endl;
    }
    grid.setCoordinate(p6, Coordinate(80, 10));
    grid.setCoordinate(p7, Coordinate(40, 10));
    grid.setCoordinate(p8, Coordinate(30, 15));
    grid.setCoordinate(p9, Coordinate(60, 10));
    grid.setCoordinate(p10, Coordinate(50, 0));

    /*
    GameClock& clock = game->getClock();
    clock.start();
    const auto interval = chrono::duration<double, milli>(10.0 / clock.getTps());
    auto next_tick = chrono::steady_clock::now();
    int elapsed = 0;

    std::cout << "PLAYER COUNT: " << home.getPlayers().size() << '\n';
    while (!game->isFinished()) {
        next_tick += chrono::duration_cast<chrono::steady_clock::duration>(interval);
        elapsed++;
        game->tick();

        int count = 0;
        for (const auto& p : home.getPlayers()) {
            PlayerActions::shoot(*game, *p, engine->getShotLogger());
            count++;
        }

        this_thread::sleep_until(next_tick);
    }
    */
}

void EngineContext::GetPlayerPositions(const int gameID, Coordinate *positions) const {
    const GameRegistry& registry = engine->getGameRegistry();
    const auto game = registry.getGame(gameID);
    if (!game || !positions) {
        return;
    }
    const auto& players = game->getGrid().getPlayers();
    for (int i = 0; i < 10; i++) {
        if (players[i]->isOnCourt()) {
            positions[i] = players[i]->getCoordinate().value();
        } else {
            positions[i] = Coordinate(-9999, -9999);
        }
    }
}
bool EngineContext::GetGameSnapshot(const int gameId, GameSnapshot *gameSnapshot) const {
    cout << "FIRING GAME SNAPSHOT" << endl;
    if (gameSnapshot == nullptr) {
        cout << "SNAPSHOT IS NULL" << endl;
        return false;
    }

    const GameRegistry& registry = engine->getGameRegistry();
    const auto game = registry.getGame(gameId);
    if (game == nullptr) {
        cout << "GAME DOES NOT EXIST OR IS NULL" << endl;
        return false;
    }
    const auto& clock = game->getClock();
    const string gameTime = TimeUtil::formatGameTime(clock.getTimeLeft(), 60);
    const string shotClockTime = TimeUtil::formatGameTime(clock.getShotClockTime(), 5);
    const string period = game->getPeriodString();
    const auto& home = game->getHome();
    const auto& away = game->getAway();
    TeamSnapshot homeSnapshot{};
    TeamSnapshot awaySnapshot{};

    int homeIndex = 0;
    int awayIndex = 0;

    for (const Player* player : game->getGrid().getPlayers()) {
        if (player == nullptr) {
            continue;
        }
        PlayerSnapshot playerSnapshot{};
        playerSnapshot.id = player->getId();
        playerSnapshot.position = player->getPosition();
        if (const auto& coordinate = player->getCoordinate()) {
            playerSnapshot.coordinate = *coordinate;
            playerSnapshot.hasCoordinate = true;
        } else {
            playerSnapshot.hasCoordinate = false;
        }
        if (!player->getTeam()) {
            continue;
        }
        if (player->getTeam()->getId() == home->getId()) {
            homeSnapshot.players[homeIndex++] = playerSnapshot;
        } else if (player->getTeam()->getId() == away->getId()) {
            awaySnapshot.players[awayIndex++] = playerSnapshot;
        }
    }
    gameSnapshot->id = gameId;
    snprintf(gameSnapshot->gameClock, sizeof(gameSnapshot->gameClock), "%s", gameTime.c_str());
    snprintf(gameSnapshot->shotClock, sizeof(gameSnapshot->shotClock), "%s", shotClockTime.c_str());
    snprintf(gameSnapshot->period, sizeof(gameSnapshot->period), "%s",  period.c_str());
    gameSnapshot->clockActive = game->getClock().isRunning();

    homeSnapshot.id = home->getId();
    homeSnapshot.score = game->getHomeScore();

    awaySnapshot.id = away->getId();
    awaySnapshot.score = game->getAwayScore();

    gameSnapshot->home = homeSnapshot;
    gameSnapshot->away = awaySnapshot;
    cout << "SUCCESSFULLY FIRED GAME SNAPSHOT" << endl;
    return true;
}
bool EngineContext::CreateLeague(const string& name, const int teams) const {
    if (!engine) {
        return false;
    }
    return engine->createLeague(name, teams);
}

extern "C" {
    __declspec(dllexport) void hello() {
        engineLibrary.hello();
    }

    inline __declspec(dllexport) bool CreateBasketballEngine() {
        return engineLibrary.CreateBasketballEngine();
    }

    inline __declspec(dllexport) bool DestroyBasketballEngine() {
        return engineLibrary.DestroyBasketballEngine();
    }
    inline __declspec(dllexport) bool CreateLeague(const char* name, const int teams) {
        if (name == nullptr) {
            return false;
        }
        return engineLibrary.CreateLeague( std::string(name), teams);
    }

    __declspec(dllexport)
    bool StartGame(const int gameId) {
        return engineLibrary.StartGame(gameId);
    }
    __declspec(dllexport)
    void GetPlayerPositions(const int gameID, Coordinate* positions) {
        engineLibrary.GetPlayerPositions(gameID, positions);
    }
    __declspec(dllexport) bool GetGameSnapshot(const int gameId, GameSnapshot* gameSnapshot) {
        return engineLibrary.GetGameSnapshot(gameId, gameSnapshot);
    }
}
