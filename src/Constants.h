#pragma once

const int WINDOW_WIDTH      = 800;
const int WINDOW_HEIGHT     = 600;

const int GRID_COLS         = 20;
const int GRID_ROWS         = 15;
const int TILE_SIZE         = 32;

const int GAME_AREA_WIDTH   = 640;   
const int GAME_AREA_HEIGHT  = 480;   

const int PANEL_WIDTH       = 160;  
const int HUD_HEIGHT        = 120;   

const int TILE_PATH     = 0;  
const int TILE_GRASS    = 1;   
const int TILE_WATER    = 2;   // didnt implement this either. could have added a fan tower which would have pushed the enemies to the water
const int TILE_STONE    = 3;   
const int TILE_BASE     = 4;   
const int TILE_ENTRY    = 5;  
const int TILE_TREE     = 6;   
const int TILE_SPIKE    = 7;   
// const int TILE_BUSH  = 8;   // not implementing this


const int TOWER_CANNON      = 0;
const int TOWER_SNIPER      = 1;
const int TOWER_MACHINEGUN  = 2;
const int TOWER_SLOW        = 3;
const int TOWER_SPIKE       = 4;   // a special tower which can be placed on the path.. not
//not very powerful tho

const int ENEMY_BASIC       = 0;
const int ENEMY_FAST        = 1;
const int ENEMY_TANK        = 2;
const int ENEMY_FLYING      = 3;
const int ENEMY_SPLIT       = 4;   //useless again...


const int   CANNON_COST         = 100;
const int   CANNON_DAMAGE       = 50;
const float CANNON_RANGE        = 128.0f;   
const float CANNON_FIRE_RATE    = 0.8f;    


const int   SNIPER_COST         = 125;
const int   SNIPER_DAMAGE       = 100;
const float SNIPER_RANGE        = 256.0f;   
const float SNIPER_FIRE_RATE    = 0.3f;     


const int   MACHINEGUN_COST         = 75;
const int   MACHINEGUN_DAMAGE       = 10;
const float MACHINEGUN_RANGE        = 80.0f;    
const float MACHINEGUN_FIRE_RATE    = 5.0f;    


const int   SLOW_COST           = 80;
const int   SLOW_DAMAGE         = 0;
const float SLOW_RANGE          = 96.0f;   
const float SLOW_FACTOR         = 0.5f;     
const float SLOW_DURATION       = 2.0f;     


const int   SPIKE_COST          = 50;
const int   SPIKE_DAMAGE        = 20;
const float SPIKE_COOLDOWN      = 0.5f;     


const int   BASIC_HP        = 100;
const float BASIC_SPEED     = 80.0f;    
const int   BASIC_REWARD    = 10;

const int   FAST_HP         = 30;
const float FAST_SPEED      = 180.0f;
const int   FAST_REWARD     = 15;

const int   TANK_HP         = 400;
const float TANK_SPEED      = 35.0f;
const int   TANK_REWARD     = 25;

const int   FLYING_HP       = 60;
const float FLYING_SPEED    = 90.0f;
const int   FLYING_REWARD   = 20;
//useless now.
const int   SPLIT_HP        = 100;
const float SPLIT_SPEED     = 80.0f;
const int   SPLIT_REWARD    = 30;
const int   SPLIT_SPAWN_COUNT = 2;   

const float CANNON_PROJECTILE_SPEED     = 180.0f;   
const float MACHINEGUN_PROJECTILE_SPEED = 320.0f;   
const float SNIPER_PROJECTILE_SPEED     = 600.0f;   

const int STARTING_LIVES        = 20;
const int STARTING_DIAMONDS     = 150;
const int MAX_ENEMIES           = 100;
const int MAX_TOWERS            = 50;
const int MAX_PROJECTILES       = 200;
const int TOTAL_WAVES           = 5;
const float WAVE_BREAK_DURATION     = 3.0f;
const float SPAWN_INTERVAL_BASE     = 1.0f;
const int   LEVEL_COUNT             = 3;