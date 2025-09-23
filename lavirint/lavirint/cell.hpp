#include "gameStats.hpp"
using namespace std;

class Cell {
public:
    virtual const string stringify() const = 0;
    virtual bool canBeEntered();
    virtual void enter(GameStats& stats);
    virtual void currentAbility(GameStats& stats);
    virtual ~Cell() = default;
};

class Wall final : public Cell {
public:
    const string stringify() const override;
    bool canBeEntered() override;
};

class Robot final : public Cell {
public:
    const string stringify() const override;
};

class Path final : public Cell {
public:
    const string stringify() const override;
};

class Minotaur final : public Cell {
public:
    const string stringify() const override;
};

class Exit final : public Cell {
public:
    const string stringify() const override;
};

class Entrance final : public Cell {
public:
    const string stringify() const override;
    bool canBeEntered() override;
};

class Sword final : public Cell {
public:
    void enter(GameStats& stats) override;
};

class FogOfWar final : public Cell {
public:
    void enter(GameStats& stats) override;
};

class Shield final : public Cell {
public:
    void enter(GameStats& stats) override;
};

class Hammer final : public Cell {
public:
    void enter(GameStats& stats) override;
};

struct Mystery : Cell {
    const std::string stringify() const override;
    void enter(GameStats& stats) override;
};

