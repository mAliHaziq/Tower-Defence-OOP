#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include "Entity.h"
#include "../Constants.h"

class Enemy : public Entity {
protected:
    int   hp;
    int   maxHp;
    float speed;
    float baseSpeed;
    int   reward;
    bool  flying;

    sf::Vector2f* waypoints;
    int           waypointCount;
    int           currentWaypoint;

    float slowTimer;

    sf::Sprite* sprite;

public:
    Enemy(sf::Vector2f pos, int hp, float speed, int reward, bool flying = false);
    virtual ~Enemy();

    virtual void move(float dt) = 0;
    virtual void takeDamage(int amount) = 0;

    virtual void update(float dt);
    virtual void render(sf::RenderWindow& window) override;

    void setWaypoints(sf::Vector2f* pts, int count);

    void applySlow(float factor, float duration);
    void updateSlow(float dt);

    void renderHpBar(sf::RenderWindow& window);

    int   getHp()      const { return hp; }
    int   getMaxHp()   const { return maxHp; }
    float getSpeed()   const { return speed; }
    int   getReward()  const { return reward; }
    bool  isFlying()   const { return flying; }
    bool  isAlive()    const { return hp > 0; }
    int   getType()    const { return enemyType; }

    sf::Vector2f* getWaypointsPtr()          const { return waypoints; }
    int           getRemainingWaypointCount() const { return waypointCount - currentWaypoint; }
    int           getCurrentWaypoint()        const { return currentWaypoint; }
    virtual sf::Vector2f getVelocity() const {
        if (!waypoints || currentWaypoint >= waypointCount) return {0.f, 0.f};
        sf::Vector2f dir = waypoints[currentWaypoint] - position;
        float dist = std::sqrt(dir.x*dir.x + dir.y*dir.y);
        if (dist == 0.f) return {0.f, 0.f};
        return (dir / dist) * speed;
    }

    void setSprite(const sf::Texture& tex);

protected:
    int enemyType;
};