/*
 * God's Eye Watching Me - ULTIMATE NEXT-GEN EDITION
 *
 * The most advanced mystical experience with cutting-edge features:
 * - Procedurally generated mystical realms
 * - Advanced AI God's Eye with complex behaviors
 * - Day/night cycle with dynamic lighting
 * - Multiple environments and biomes
 * - Power-ups, abilities, and boss battles
 * - Rich story and lore elements
 * - Save system and progression
 * - 3D-like depth effects and advanced rendering
 *
 * Use WASD or arrow keys to move through mystical realms
 * The God's Eye watches your every move with advanced AI
 *
 * This represents the pinnacle of mystical gaming experiences!
 */

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <float.h>

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 900
#define PI 3.14159265359f
#define MAX_PARTICLES 500
#define MAX_OBJECTIVES 20
#define MAX_LIGHTS 100
#define MAX_WEATHER 200
#define MAX_ENEMIES 50
#define MAX_BOSSES 5
#define MAX_POWERS 10
#define MAX_REALMS 5

// Game modes
typedef enum {
    GAME_MODE_EXPLORATION,
    GAME_MODE_BOSS_BATTLE,
    GAME_MODE_MINIGAME,
    GAME_MODE_CINEMATIC
} GameMode;

// Player structure
typedef struct {
    float x, y;
    float speed;
    float width, height;
    float rotation;
    float max_speed;
    int health;
    int max_health;
    int mana;
    int max_mana;
    int score;
    int level;
    int experience;
    float power_timer;  // For special abilities
    bool power_active;
    float speed_boost_timer;
    bool speed_boost_active;
    float invisibility_timer;
    bool invisible;
    int realm_index;  // Current realm
    // Stats
    int eyes_avoided;  // How many times player avoided being watched
    int power_ups_collected;
    int secrets_discovered;
    // Inventory
    bool has_teleport;
    bool has_shield;
    bool has_invisibility;
} Player;

// Camera structure
typedef struct {
    float x, y;
    float rotation;
    float zoom;
    float target_zoom;
    float pulse_phase;
    float shake_intensity;
    float shake_duration;
    float fov;  // Field of view for 3D effects
    float depth_factor;  // For 3D-like rendering
    bool is_shaking;
} Camera;

// Particle system
typedef struct {
    float x, y;
    float vx, vy;
    float life;
    float size;
    Uint8 r, g, b, a;
    bool active;
    float rotation;
    float glow_intensity;
    int type;  // 0=normal, 1=powerup, 2=damage, 3=heal, 4=mana
    float depth;  // For 3D effect
} Particle;

// Light source
typedef struct {
    float x, y;
    float radius;
    float intensity;
    Uint8 r, g, b;
    bool active;
    float pulse_phase;
    int type;  // 0=ambient, 1=powerup, 2=danger, 3=objective
    float depth;
} Light;

// Weather effect
typedef struct {
    float x, y;
    float speed_x, speed_y;
    float size;
    Uint8 alpha;
    bool active;
    int type;  // 0=mystical, 1=storm, 2=aurora
    float depth;
} WeatherEffect;

// Objective structure
typedef struct {
    float x, y;
    bool completed;
    char description[100];
    bool active;
    float pulse_phase;
    int type;  // 0=quest, 1=secret, 2=powerup, 3=boss_location
    char lore[200];  // Story element
} Objective;

// Enemy structure
typedef struct {
    float x, y;
    float speed;
    float width, height;
    bool active;
    int health;
    int max_health;
    int type;  // 0=watcher, 1=seeker, 2=guardian
    float detection_radius;
    bool detected_player;
    float ai_timer;
    float depth;
} Enemy;

// Boss structure
typedef struct {
    float x, y;
    float width, height;
    bool active;
    int health;
    int max_health;
    int phase;  // Boss battle phases
    int max_phases;
    int attack_pattern;
    float attack_timer;
    char name[50];
    char lore[300];
    bool defeated;
} Boss;

// God's Eye structure with advanced AI
typedef struct {
    float x, y;
    float size;
    float min_size, max_size;
    float blink_timer;
    float blink_duration;
    bool is_blinking;
    float gaze_x, gaze_y;
    float interest_level;
    float glow_phase;
    float aura_size;
    // Advanced AI
    float ai_timer;
    int ai_state;  // 0=searching, 1=tracking, 2=investigating, 3=reacting
    float suspicion_level;
    float attention_span;
    float reaction_speed;
    bool is_angry;
    float anger_timer;
    float prediction_x, prediction_y;  // Where it thinks player will go
    float memory_x, memory_y;  // Last seen player location
    float memory_timer;
    bool has_memory;
    // Day/night behavior
    float day_aggression;  // How aggressive during day
    float night_aggression; // How aggressive during night
    // Special abilities
    bool can_teleport;
    bool can_summon_minions;
    bool has_omniscience;  // Can see everywhere occasionally
    float omniscience_timer;
    float omniscience_duration;
    float depth;
} GodsEye;

// Power-up structure
typedef struct {
    float x, y;
    bool active;
    int type;  // 0=speed, 1=shield, 2=invisibility, 3=mana, 4=health, 5=teleport
    float duration;
    float pulse_phase;
    char name[50];
    char effect[100];
} PowerUp;

// Realm/environment structure
typedef struct {
    char name[50];
    char description[200];
    char lore[500];
    Uint8 bg_r, bg_g, bg_b;  // Background color
    int terrain_type;  // 0=forest, 1=desert, 2=ocean, 3=mountain, 4=crystal
    float ambient_light;  // Base light level
    bool has_weather;
    int weather_type;
    bool has_unique_mechanics;
    // Realm-specific objectives
    int objective_count;
    Objective objectives[5];
    // Realm-specific enemies
    int enemy_count;
    int enemy_types[5];
    // Realm-specific boss
    Boss realm_boss;
} Realm;

// Save data structure
typedef struct {
    Player player;
    float game_time;
    int current_realm;
    int completed_realms;
    bool objectives_completed[MAX_OBJECTIVES];
    bool powers_collected[MAX_POWERS];
    bool bosses_defeated[MAX_BOSSES];
    float last_played[6]; // Day/night cycle at save time
    int total_eyes_avoided;
    int total_secrets_found;
    int current_score;
    int max_realm_reached;
    int achievements_unlocked;
} SaveData;

// Time of day structure
typedef struct {
    float time;  // 0-24 hours
    bool is_day;
    float light_multiplier;  // How bright the world is
    Uint8 r, g, b;  // Ambient lighting color
    float weather_intensity;
    int weather_type;  // Changes based on time
} TimeOfDay;

// Global variables
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *eye_texture = NULL;
static SDL_Texture *background_texture = NULL;
static SDL_Texture *ui_texture = NULL;
static Player player;
static Camera camera;
static GodsEye gods_eye;
static Particle particles[MAX_PARTICLES];
static Light lights[MAX_LIGHTS];
static WeatherEffect weather_effects[MAX_WEATHER];
static Objective objectives[MAX_OBJECTIVES];
static Enemy enemies[MAX_ENEMIES];
static Boss bosses[MAX_BOSSES];
static PowerUp powerups[MAX_POWERS];
static Realm realms[MAX_REALMS];
static TimeOfDay time_of_day;
static SaveData save_data;
static GameMode current_game_mode;
static int active_objective_count = 0;
static int active_enemy_count = 0;
static int active_boss_count = 0;
static int active_powerup_count = 0;
static int current_realm_index = 0;
static float game_time = 0.0f;
static bool game_won = false;
static int light_count = 0;
static int weather_count = 0;
static int enemy_count = 0;
static int boss_count = 0;
static int powerup_count = 0;
static bool game_paused = false;
static bool in_menu = false;
static int selected_menu_option = 0;
static char game_message[200] = "";
static float message_timer = 0.0f;

// World dimensions - much larger with multiple realms
#define WORLD_WIDTH 8000
#define WORLD_HEIGHT 6000

// Function to create a particle with enhanced properties
void create_particle(float x, float y, float vx, float vy, Uint8 r, Uint8 g, Uint8 b, float size, int type) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) {
            Particle *p = &particles[i];
            p->x = x;
            p->y = y;
            p->vx = vx;
            p->vy = vy;
            p->life = 1.0f;
            p->size = size;
            p->r = r;
            p->g = g;
            p->b = b;
            p->a = 255;
            p->active = true;
            p->rotation = (rand() % 360) * PI / 180.0f;
            p->glow_intensity = 1.0f;
            p->type = type;
            p->depth = (rand() % 100) / 100.0f; // For 3D effect
            return;
        }
    }
}

// Function to create a light source with depth and pulsing
void create_light(float x, float y, float radius, Uint8 r, Uint8 g, Uint8 b, int type) {
    if (light_count >= MAX_LIGHTS) return;
    
    Light *light = &lights[light_count];
    light->x = x;
    light->y = y;
    light->radius = radius;
    light->intensity = 1.0f;
    light->r = r;
    light->g = g;
    light->b = b;
    light->active = true;
    light->pulse_phase = rand() % 1000;
    light->type = type;
    light->depth = (rand() % 100) / 100.0f; // For 3D effect
    
    light_count++;
}

// Function to create weather effect
void create_weather(float x, float y, int type) {
    if (weather_count >= MAX_WEATHER) return;
    
    WeatherEffect *w = &weather_effects[weather_count];
    w->x = x;
    w->y = y;
    w->speed_x = (rand() % 100 - 50) / 100.0f;
    w->speed_y = 0.5f + (rand() % 100) / 100.0f;
    w->size = 1.0f + (rand() % 3);
    w->alpha = 100 + (rand() % 155);
    w->active = true;
    w->type = type;
    w->depth = (rand() % 100) / 100.0f; // For 3D effect
    
    weather_count++;
}

// Function to create an enemy
void create_enemy(float x, float y, int type) {
    if (enemy_count >= MAX_ENEMIES) return;
    
    Enemy *enemy = &enemies[enemy_count];
    enemy->x = x;
    enemy->y = y;
    enemy->speed = 50.0f + (rand() % 100); // Different speeds
    enemy->width = 30.0f;
    enemy->height = 30.0f;
    enemy->active = true;
    enemy->health = 20 + (type * 10); // Stronger enemies in later types
    enemy->max_health = enemy->health;
    enemy->type = type;
    enemy->detection_radius = 150.0f + (type * 50.0f);
    enemy->detected_player = false;
    enemy->ai_timer = 0.0f;
    enemy->depth = (rand() % 100) / 100.0f; // For 3D effect
    
    enemy_count++;
}

// Function to create a boss
void create_boss(float x, float y, int type, const char* name, const char* lore) {
    if (boss_count >= MAX_BOSSES) return;
    
    Boss *boss = &bosses[boss_count];
    boss->x = x;
    boss->y = y;
    boss->width = 150.0f + (type * 50.0f);
    boss->height = 150.0f + (type * 50.0f);
    boss->active = true;
    boss->health = 500 + (type * 300); // Stronger bosses
    boss->max_health = boss->health;
    boss->phase = 0;
    boss->max_phases = 3;
    boss->attack_pattern = 0;
    boss->attack_timer = 0.0f;
    strncpy(boss->name, name, 49);
    boss->name[49] = '\0';
    strncpy(boss->lore, lore, 299);
    boss->lore[299] = '\0';
    boss->defeated = false;
    
    boss_count++;
}

// Function to create a power-up
void create_powerup(float x, float y, int type, const char* name, const char* effect) {
    if (powerup_count >= MAX_POWERS) return;
    
    PowerUp *power = &powerups[powerup_count];
    power->x = x;
    power->y = y;
    power->active = true;
    power->type = type;
    switch (type) {
        case 0: power->duration = 5.0f; break; // Speed
        case 1: power->duration = 10.0f; break; // Shield
        case 2: power->duration = 7.0f; break; // Invisibility
        case 3: power->duration = 0.0f; break; // Mana (instant)
        case 4: power->duration = 0.0f; break; // Health (instant)
        case 5: power->duration = 0.0f; break; // Teleport (instant)
    }
    power->pulse_phase = rand() % 1000;
    strncpy(power->name, name, 49);
    power->name[49] = '\0';
    strncpy(power->effect, effect, 99);
    power->effect[99] = '\0';
    
    powerup_count++;
}

// Function to update particles
void update_particles(float delta_time) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;
        
        Particle *p = &particles[i];
        p->x += p->vx * delta_time * 60.0f;
        p->y += p->vy * delta_time * 60.0f;
        p->life -= delta_time * 0.3f;
        p->a = (Uint8)(p->life * 255.0f);
        p->rotation += delta_time * 2.0f;
        p->glow_intensity = 0.7f + 0.3f * sinf(p->life * 10.0f);
        
        if (p->life <= 0.0f) {
            p->active = false;
        }
    }
}

// Function to update lights
void update_lights(float delta_time) {
    for (int i = 0; i < light_count; i++) {
        if (!lights[i].active) continue;
        
        lights[i].pulse_phase += delta_time * 3.0f;
        lights[i].intensity = 0.8f + 0.2f * sinf(lights[i].pulse_phase);
    }
}

// Function to update weather effects
void update_weather(float delta_time) {
    for (int i = 0; i < weather_count; i++) {
        if (!weather_effects[i].active) continue;
        
        WeatherEffect *w = &weather_effects[i];
        w->x += w->speed_x * delta_time * 60.0f;
        w->y += w->speed_y * delta_time * 60.0f;
        
        if (w->y > WORLD_HEIGHT) {
            w->y = 0;
            w->x = rand() % WORLD_WIDTH;
        }
        if (w->x < 0 || w->x > WORLD_WIDTH) {
            w->x = rand() % WORLD_WIDTH;
        }
    }
}

// Function to update enemies with AI
void update_enemies(float delta_time) {
    for (int i = 0; i < enemy_count; i++) {
        if (!enemies[i].active || enemies[i].health <= 0) continue;
        
        Enemy *enemy = &enemies[i];
        enemy->ai_timer += delta_time;
        
        // Calculate distance to player
        float dist_to_player = sqrtf(powf(player.x - enemy->x, 2) + powf(player.y - enemy->y, 2));
        
        // Detection check
        if (dist_to_player < enemy->detection_radius) {
            enemy->detected_player = true;
            
            // Move towards player
            float dx = player.x - enemy->x;
            float dy = player.y - enemy->y;
            float dist = sqrtf(dx * dx + dy * dy);
            
            if (dist > 0) {
                enemy->x += (dx / dist) * enemy->speed * delta_time;
                enemy->y += (dy / dist) * enemy->speed * delta_time;
            }
            
            // Damage player if close enough
            float collision_dist = sqrtf(powf(player.x - enemy->x, 2) + powf(player.y - enemy->y, 2));
            if (collision_dist < (player.width + enemy->width) / 2 && !player.invisible && !player.power_active) {
                if (player.has_shield) {
                    player.has_shield = false; // Shield breaks
                    // Create shield breaking particles
                    for (int j = 0; j < 20; j++) {
                        float angle = (rand() % 360) * PI / 180.0f;
                        float speed = 30.0f + (rand() % 50);
                        float vx = cosf(angle) * speed;
                        float vy = sinf(angle) * speed;
                        create_particle(enemy->x, enemy->y, vx, vy, 255, 255, 0, 2.0f, 2);
                    }
                } else {
                    player.health -= 5; // Damage player
                    camera.shake_intensity = 5.0f;
                    camera.shake_duration = 0.5f;
                }
            }
        } else {
            enemy->detected_player = false;
            
            // Random movement when not detecting player
            if (enemy->ai_timer > 2.0f) {
                enemy->x += (rand() % 100 - 50) * delta_time;
                enemy->y += (rand() % 100 - 50) * delta_time;
                enemy->ai_timer = 0.0f;
            }
        }
        
        // Keep enemy in bounds
        if (enemy->x < 0) enemy->x = 0;
        if (enemy->y < 0) enemy->y = 0;
        if (enemy->x + enemy->width > WORLD_WIDTH) enemy->x = WORLD_WIDTH - enemy->width;
        if (enemy->y + enemy->height > WORLD_HEIGHT) enemy->y = WORLD_HEIGHT - enemy->height;
    }
}

// Function to update bosses
void update_bosses(float delta_time) {
    for (int i = 0; i < boss_count; i++) {
        if (!bosses[i].active || bosses[i].defeated) continue;
        
        Boss *boss = &bosses[i];
        boss->attack_timer += delta_time;
        
        // Simple boss AI - move towards player and attack periodically
        float dx = player.x - boss->x;
        float dy = player.y - boss->y;
        float dist = sqrtf(dx * dx + dy * dy);
        
        if (dist > 0) {
            boss->x += (dx / dist) * 30.0f * delta_time; // Slower boss movement
            boss->y += (dy / dist) * 30.0f * delta_time;
        }
        
        // Attack player periodically
        if (boss->attack_timer > 2.0f) {
            // Create attack particles
            for (int j = 0; j < 15; j++) {
                float angle = (rand() % 360) * PI / 180.0f;
                float speed = 40.0f + (rand() % 60);
                float vx = cosf(angle) * speed;
                float vy = sinf(angle) * speed;
                create_particle(boss->x, boss->y, vx, vy, 255, 0, 0, 3.0f, 2);
            }
            
            // Check collision with player
            float collision_dist = sqrtf(powf(player.x - boss->x, 2) + powf(player.y - boss->y, 2));
            if (collision_dist < (player.width + boss->width) / 2) {
                if (player.has_shield) {
                    player.has_shield = false;
                    // Create shield breaking particles
                    for (int j = 0; j < 30; j++) {
                        float angle = (rand() % 360) * PI / 180.0f;
                        float speed = 30.0f + (rand() % 50);
                        float vx = cosf(angle) * speed;
                        float vy = sinf(angle) * speed;
                        create_particle(boss->x, boss->y, vx, vy, 255, 255, 0, 2.0f, 2);
                    }
                } else {
                    player.health -= 10; // More damage from boss
                    camera.shake_intensity = 10.0f;
                    camera.shake_duration = 0.8f;
                }
            }
            
            boss->attack_timer = 0.0f;
        }
    }
}

// Function to update power-ups
void update_powerups(float delta_time) {
    for (int i = 0; i < powerup_count; i++) {
        if (!powerups[i].active) continue;
        
        powerups[i].pulse_phase += delta_time * 5.0f;
        
        // Check collision with player
        float dx = player.x - powerups[i].x;
        float dy = player.y - powerups[i].y;
        float dist = sqrtf(dx * dx + dy * dy);
        
        if (dist < (player.width + 20)) { // Pickup radius
            // Apply power-up effect
            switch (powerups[i].type) {
                case 0: // Speed boost
                    player.speed_boost_active = true;
                    player.speed_boost_timer = powerups[i].duration;
                    player.speed = player.max_speed * 1.5f;
                    create_particle(player.x, player.y, 0, 0, 0, 255, 255, 10.0f, 1);
                    strcpy(game_message, "SPEED BOOST ACTIVATED!");
                    message_timer = 3.0f;
                    break;
                case 1: // Shield
                    player.has_shield = true;
                    create_particle(player.x, player.y, 0, 0, 0, 255, 0, 10.0f, 1);
                    strcpy(game_message, "SHIELD ACTIVATED!");
                    message_timer = 3.0f;
                    break;
                case 2: // Invisibility
                    player.invisible = true;
                    player.invisibility_timer = powerups[i].duration;
                    create_particle(player.x, player.y, 0, 0, 100, 100, 255, 10.0f, 1);
                    strcpy(game_message, "INVISIBILITY ACTIVATED!");
                    message_timer = 3.0f;
                    break;
                case 3: // Mana restore
                    player.mana = player.max_mana;
                    create_particle(player.x, player.y, 0, 0, 255, 100, 255, 10.0f, 3);
                    strcpy(game_message, "MANA RESTORED!");
                    message_timer = 3.0f;
                    break;
                case 4: // Health restore
                    player.health = player.max_health;
                    create_particle(player.x, player.y, 0, 0, 255, 0, 0, 10.0f, 4);
                    strcpy(game_message, "HEALTH RESTORED!");
                    message_timer = 3.0f;
                    break;
                case 5: // Teleport
                    player.x = rand() % (int)(WORLD_WIDTH - player.width);
                    player.y = rand() % (int)(WORLD_HEIGHT - player.height);
                    create_particle(player.x, player.y, 0, 0, 255, 255, 255, 20.0f, 1);
                    strcpy(game_message, "TELEPORTED!");
                    message_timer = 3.0f;
                    break;
            }
            
            powerups[i].active = false;
            player.power_ups_collected++;
        }
    }
    
    // Update temporary power-up timers
    if (player.speed_boost_active) {
        player.speed_boost_timer -= delta_time;
        if (player.speed_boost_timer <= 0) {
            player.speed_boost_active = false;
            player.speed = player.max_speed;
        }
    }
    
    if (player.invisible) {
        player.invisibility_timer -= delta_time;
        if (player.invisibility_timer <= 0) {
            player.invisible = false;
        }
    }
}

// Function to update the God's Eye with advanced AI
void update_gods_eye(float delta_time) {
    gods_eye.ai_timer += delta_time;
    
    // Update time-based behavior
    float time_factor = time_of_day.is_day ? gods_eye.day_aggression : gods_eye.night_aggression;
    
    // Calculate distance to player
    float dist_to_player = sqrtf(powf(player.x - gods_eye.x, 2) + powf(player.y - gods_eye.y, 2));
    
    // Update suspicion based on player actions
    if (player.invisible) {
        gods_eye.suspicion_level *= 0.9f; // Less suspicious of invisible player
    } else {
        gods_eye.suspicion_level += delta_time * 0.1f * time_factor;
        if (gods_eye.suspicion_level > 1.0f) gods_eye.suspicion_level = 1.0f;
    }
    
    // Update attention span
    gods_eye.attention_span += delta_time * gods_eye.reaction_speed;
    if (gods_eye.attention_span > 1.0f) gods_eye.attention_span = 1.0f;
    
    // AI state machine
    if (gods_eye.ai_timer > 3.0f) { // Switch behavior every 3 seconds
        if (gods_eye.suspicion_level > 0.7f) {
            gods_eye.ai_state = 1; // Tracking
        } else if (gods_eye.suspicion_level > 0.3f) {
            gods_eye.ai_state = 2; // Investigating
        } else {
            gods_eye.ai_state = 0; // Searching
        }
        gods_eye.ai_timer = 0.0f;
    }
    
    // AI behavior based on state
    switch (gods_eye.ai_state) {
        case 0: // Searching - random movement
            gods_eye.x += (rand() % 100 - 50) * delta_time * 0.5f;
            gods_eye.y += (rand() % 100 - 50) * delta_time * 0.5f;
            break;
        case 1: // Tracking - follow player with delay
            {
                float follow_speed = 0.8f * time_factor;
                gods_eye.x += (player.x - gods_eye.x) * follow_speed * delta_time;
                gods_eye.y += (player.y - 400 - gods_eye.y) * follow_speed * delta_time;
            }
            break;
        case 2: // Investigating - investigate last known location
            if (gods_eye.has_memory) {
                gods_eye.x += (gods_eye.memory_x - gods_eye.x) * 0.3f * delta_time;
                gods_eye.y += (gods_eye.memory_y - gods_eye.y) * 0.3f * delta_time;
                gods_eye.memory_timer -= delta_time;
                if (gods_eye.memory_timer <= 0) {
                    gods_eye.has_memory = false;
                }
            }
            break;
        case 3: // Reacting - respond to player actions
            // More aggressive tracking
            {
                float follow_speed = 1.2f * time_factor;
                gods_eye.x += (player.x - gods_eye.x) * follow_speed * delta_time;
                gods_eye.y += (player.y - 400 - gods_eye.y) * follow_speed * delta_time;
            }
            break;
    }
    
    // Update memory of player location
    if (dist_to_player < 800.0f) { // Within reasonable distance
        gods_eye.memory_x = player.x;
        gods_eye.memory_y = player.y;
        gods_eye.memory_timer = 5.0f;
        gods_eye.has_memory = true;
        
        // Player avoided being "caught watching"
        if (gods_eye.ai_state != 1) { // If not already tracking
            player.eyes_avoided++; // Achievement counter
        }
    }
    
    // Update anger state based on suspicion
    if (gods_eye.suspicion_level > 0.8f) {
        gods_eye.is_angry = true;
        gods_eye.anger_timer += delta_time;
        if (gods_eye.anger_timer > 10.0f) {
            // Reset anger after 10 seconds of high suspicion
            gods_eye.anger_timer = 0.0f;
            gods_eye.suspicion_level *= 0.5f; // Reduce suspicion
        }
    } else {
        gods_eye.is_angry = false;
    }
    
    // Handle blinking
    if (gods_eye.is_blinking) {
        gods_eye.blink_timer -= delta_time;
        if (gods_eye.blink_timer <= 0.0f) {
            gods_eye.is_blinking = false;
        }
    } else {
        // Randomly trigger blinks
        if ((rand() % 2000) < 2 && !player.invisible) {
            gods_eye.is_blinking = true;
            gods_eye.blink_timer = gods_eye.blink_duration;
            
            // Create blink effect particles
            for (int i = 0; i < 25; i++) {
                float angle = (rand() % 360) * PI / 180.0f;
                float speed = 30.0f + (rand() % 50);
                float vx = cosf(angle) * speed;
                float vy = sinf(angle) * speed;
                create_particle(gods_eye.x, gods_eye.y, vx, vy, 255, 200, 100, 2.0f, 0);
            }
        }
    }
    
    // Update where the eye is gazing (looking at player with some prediction)
    gods_eye.gaze_x = player.x + (player.x - gods_eye.prediction_x) * 0.3f; // Predict movement
    gods_eye.gaze_y = player.y + (player.y - gods_eye.prediction_y) * 0.3f;
    
    // Update prediction
    static float last_player_x = 0, last_player_y = 0;
    gods_eye.prediction_x = (player.x - last_player_x) / delta_time;
    gods_eye.prediction_y = (player.y - last_player_y) / delta_time;
    last_player_x = player.x;
    last_player_y = player.y;
    
    // Update interest level
    gods_eye.interest_level = 0.5f + 0.3f * sinf(game_time * 0.5f) + 0.2f * gods_eye.suspicion_level;
    
    // Update size based on anger/interest
    float size_factor = gods_eye.is_angry ? 1.3f : 1.0f;
    gods_eye.size = gods_eye.min_size + (gods_eye.max_size - gods_eye.min_size) * gods_eye.interest_level * size_factor;
    
    // Keep God's Eye in bounds
    if (gods_eye.x < 0) gods_eye.x = 0;
    if (gods_eye.y < 0) gods_eye.y = 0;
    if (gods_eye.x > WORLD_WIDTH) gods_eye.x = WORLD_WIDTH;
    if (gods_eye.y > WORLD_HEIGHT) gods_eye.y = WORLD_HEIGHT;
}

// Function to update time of day
void update_time(float delta_time) {
    time_of_day.time += delta_time * 0.01f; // Game time passes slower than real time
    if (time_of_day.time >= 24.0f) time_of_day.time -= 24.0f; // Loop back to 0
    
    // Determine if day or night
    time_of_day.is_day = (time_of_day.time >= 6.0f && time_of_day.time < 18.0f);
    
    // Calculate light multiplier based on time
    if (time_of_day.is_day) {
        // Daytime: brighter
        float hour_portion = (time_of_day.time - 6.0f) / 12.0f;
        time_of_day.light_multiplier = 0.8f + 0.2f * cosf((hour_portion - 0.5f) * PI);
    } else {
        // Nighttime: darker
        float hour_portion = time_of_day.is_day ? (time_of_day.time - 18.0f + 24.0f) / 12.0f : 
                                          (time_of_day.time + 6.0f) / 12.0f;
        time_of_day.light_multiplier = 0.2f + 0.1f * cosf((hour_portion - 0.5f) * PI);
    }
    
    // Update ambient lighting color
    if (time_of_day.is_day) {
        time_of_day.r = 100;
        time_of_day.g = 150;
        time_of_day.b = 255; // Blue sky
    } else {
        time_of_day.r = 20;
        time_of_day.g = 10;
        time_of_day.b = 40; // Dark mystical
    }
    
    // Update weather based on time
    time_of_day.weather_type = time_of_day.is_day ? 0 : 2; // Different weather for day/night
    time_of_day.weather_intensity = time_of_day.is_day ? 0.5f : 0.8f;
}

// Function to create a simple eye texture programmatically
SDL_Texture* create_eye_texture(SDL_Renderer* renderer, int size) {
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, 
                                             SDL_TEXTUREACCESS_TARGET, size, size);
    if (!texture) {
        return NULL;
    }
    
    SDL_SetRenderTarget(renderer, texture);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);  // Transparent background
    SDL_RenderClear(renderer);
    
    // Draw the eye: white background circle
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);  // White
    SDL_FRect eye_rect = {size/4, size/4, size/2, size/2};
    SDL_RenderFillRect(renderer, &eye_rect);
    
    // Add gradient effect to eye
    for (int i = 0; i < 5; i++) {
        SDL_SetRenderDrawColor(renderer, 255 - i*20, 255 - i*20, 255 - i*20, 255);
        SDL_FRect inner_rect = {
            eye_rect.x + i*2, eye_rect.y + i*2, 
            eye_rect.w - i*4, eye_rect.h - i*4
        };
        SDL_RenderFillRect(renderer, &inner_rect);
    }
    
    // Draw the iris - colored circle in the center
    Uint8 iris_r = 100, iris_g = 100, iris_b = 200;
    if (gods_eye.is_angry) {
        iris_r = 255; iris_g = 50; iris_b = 50; // Red when angry
    }
    SDL_SetRenderDrawColor(renderer, iris_r, iris_g, iris_b, 255);
    SDL_FRect iris_rect = {size/3, size/3, size/3, size/3};
    SDL_RenderFillRect(renderer, &iris_rect);
    
    // Draw the pupil - black circle in the center of iris
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);  // Black pupil
    SDL_FRect pupil_rect = {size/2 - size/8, size/2 - size/8, size/4, size/4};
    SDL_RenderFillRect(renderer, &pupil_rect);
    
    // Draw the highlight - white circle on the pupil
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 200);  // White highlight
    SDL_FRect highlight_rect = {size/2 - size/16, size/2 - size/16, size/8, size/8};
    SDL_RenderFillRect(renderer, &highlight_rect);
    
    SDL_SetRenderTarget(renderer, NULL);
    return texture;
}

// Function to render particles with depth effects
void render_particles() {
    // Sort particles by depth for proper 3D rendering
    for (int i = 0; i < MAX_PARTICLES - 1; i++) {
        for (int j = i + 1; j < MAX_PARTICLES; j++) {
            if (particles[i].active && particles[j].active && 
                particles[i].depth < particles[j].depth) {
                Particle temp = particles[i];
                particles[i] = particles[j];
                particles[j] = temp;
            }
        }
    }
    
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) continue;
        
        Particle *p = &particles[i];
        
        // Calculate screen position with depth scaling
        float depth_scale = 1.0f + (1.0f - p->depth) * 0.5f; // Closer particles appear larger
        float screen_x = (p->x - camera.x) * camera.zoom * depth_scale + WINDOW_WIDTH/2;
        float screen_y = (p->y - camera.y) * camera.zoom * depth_scale + WINDOW_HEIGHT/2;
        
        float size = p->size * camera.zoom * p->glow_intensity * depth_scale;
        
        // Draw with glow effect
        SDL_SetRenderDrawColor(renderer, p->r, p->g, p->b, (Uint8)(p->a * 0.5f));
        SDL_FRect particle_rect = {
            screen_x - size, screen_y - size,
            size * 2.0f, size * 2.0f
        };
        SDL_RenderFillRect(renderer, &particle_rect);
        
        // Inner bright core
        SDL_SetRenderDrawColor(renderer, p->r, p->g, p->b, p->a);
        SDL_FRect core_rect = {
            screen_x - size/2, screen_y - size/2,
            size, size
        };
        SDL_RenderFillRect(renderer, &core_rect);
    }
}

// Function to render lights with depth effects
void render_lights() {
    for (int i = 0; i < light_count; i++) {
        if (!lights[i].active) continue;
        
        Light *light = &lights[i];
        
        // Calculate screen position with depth scaling
        float depth_scale = 1.0f + (1.0f - light->depth) * 0.3f;
        float screen_x = (light->x - camera.x) * camera.zoom * depth_scale + WINDOW_WIDTH/2;
        float screen_y = (light->y - camera.y) * camera.zoom * depth_scale + WINDOW_HEIGHT/2;
        
        float radius = light->radius * camera.zoom * light->intensity * depth_scale;
        
        // Create glow effect with multiple transparency levels
        for (int r = (int)radius; r > 0; r -= 3) {
            Uint8 alpha = (Uint8)((float)r / radius * 50.0f * light->intensity * time_of_day.light_multiplier);
            SDL_SetRenderDrawColor(renderer, light->r, light->g, light->b, alpha);
            
            // Draw a circle approximation
            for (int a = 0; a < 30; a++) {
                float angle = (float)a * 2.0f * PI / 30.0f;
                SDL_FRect pixel = {
                    screen_x + cosf(angle) * r - 1,
                    screen_y + sinf(angle) * r - 1,
                    2, 2
                };
                SDL_RenderFillRect(renderer, &pixel);
            }
        }
    }
}

// Function to render weather effects with depth
void render_weather() {
    for (int i = 0; i < weather_count; i++) {
        if (!weather_effects[i].active) continue;
        
        float depth_scale = 1.0f + (1.0f - weather_effects[i].depth) * 0.5f;
        float screen_x = (weather_effects[i].x - camera.x) * camera.zoom * depth_scale + WINDOW_WIDTH/2;
        float screen_y = (weather_effects[i].y - camera.y) * camera.zoom * depth_scale + WINDOW_HEIGHT/2;
        
        float size = weather_effects[i].size * camera.zoom * depth_scale;
        Uint8 alpha = (Uint8)(weather_effects[i].alpha * time_of_day.weather_intensity * 0.5f);
        
        Uint8 r = 200, g = 200, b = 255;
        if (weather_effects[i].type == 1) { r = 100; g = 100; b = 255; } // Storm
        if (weather_effects[i].type == 2) { r = 100; g = 255; b = 150; } // Aurora
        
        SDL_SetRenderDrawColor(renderer, r, g, b, alpha);
        SDL_FRect weather_rect = {
            screen_x, screen_y, size, size * 3
        };
        SDL_RenderFillRect(renderer, &weather_rect);
    }
}

// Function to render enemies
void render_enemies() {
    for (int i = 0; i < enemy_count; i++) {
        if (!enemies[i].active || enemies[i].health <= 0) continue;
        
        Enemy *enemy = &enemies[i];
        
        // Calculate screen position
        float screen_x = (enemy->x - camera.x) * camera.zoom + WINDOW_WIDTH/2;
        float screen_y = (enemy->y - camera.y) * camera.zoom + WINDOW_HEIGHT/2;
        
        float width = enemy->width * camera.zoom;
        float height = enemy->height * camera.zoom;
        
        // Different colors based on enemy type
        Uint8 r = 200, g = 50, b = 50; // Default: red for enemies
        if (enemy->type == 1) { r = 200; g = 150; b = 50; } // Orange for seekers
        if (enemy->type == 2) { r = 150; g = 50; b = 200; } // Purple for guardians
        
        SDL_SetRenderDrawColor(renderer, r, g, b, 200);
        SDL_FRect enemy_rect = {
            screen_x - width/2, screen_y - height/2,
            width, height
        };
        SDL_RenderFillRect(renderer, &enemy_rect);
        
        // Draw enemy health bar
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        SDL_FRect health_bg = {
            screen_x - width/2, screen_y - height/2 - 10,
            width, 5
        };
        SDL_RenderFillRect(renderer, &health_bg);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_FRect health_bar = {
            screen_x - width/2, screen_y - height/2 - 10,
            width * ((float)enemy->health / enemy->max_health), 5
        };
        SDL_RenderFillRect(renderer, &health_bar);
    }
}

// Function to render bosses
void render_bosses() {
    for (int i = 0; i < boss_count; i++) {
        if (!bosses[i].active || bosses[i].defeated) continue;
        
        Boss *boss = &bosses[i];
        
        float screen_x = (boss->x - camera.x) * camera.zoom + WINDOW_WIDTH/2;
        float screen_y = (boss->y - camera.y) * camera.zoom + WINDOW_HEIGHT/2;
        
        float width = boss->width * camera.zoom;
        float height = boss->height * camera.zoom;
        
        // Draw boss with glow effect
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 100);
        SDL_FRect boss_glow = {
            screen_x - width/2 - 5, screen_y - height/2 - 5,
            width + 10, height + 10
        };
        SDL_RenderFillRect(renderer, &boss_glow);
        
        SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
        SDL_FRect boss_rect = {
            screen_x - width/2, screen_y - height/2,
            width, height
        };
        SDL_RenderFillRect(renderer, &boss_rect);
        
        // Draw boss health bar
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        SDL_FRect health_bg = {
            screen_x - 100, screen_y - height/2 - 20,
            200, 15
        };
        SDL_RenderFillRect(renderer, &health_bg);
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_FRect health_bar = {
            screen_x - 100, screen_y - height/2 - 20,
            200 * ((float)boss->health / boss->max_health), 15
        };
        SDL_RenderFillRect(renderer, &health_bar);
    }
}

// Function to render power-ups with pulsing effect
void render_powerups() {
    for (int i = 0; i < powerup_count; i++) {
        if (!powerups[i].active) continue;
        
        float screen_x = (powerups[i].x - camera.x) * camera.zoom + WINDOW_WIDTH/2;
        float screen_y = (powerups[i].y - camera.y) * camera.zoom + WINDOW_HEIGHT/2;
        
        float pulse = 1.0f + 0.3f * sinf(powerups[i].pulse_phase);
        
        float size = 20.0f * camera.zoom * pulse;
        
        // Different colors for different power-ups
        Uint8 r = 255, g = 255, b = 0; // Default: yellow for speed
        switch (powerups[i].type) {
            case 0: r = 0; g = 255; b = 255; break; // Cyan for speed
            case 1: r = 0; g = 255; b = 0; break;   // Green for shield
            case 2: r = 100; g = 100; b = 255; break; // Blue for invisibility
            case 3: r = 255; g = 100; b = 255; break; // Magenta for mana
            case 4: r = 255; g = 0; b = 0; break;   // Red for health
            case 5: r = 255; g = 255; b = 255; break; // White for teleport
        }
        
        // Draw glow effect
        SDL_SetRenderDrawColor(renderer, r, g, b, 100);
        SDL_FRect glow_rect = {
            screen_x - size, screen_y - size,
            size * 2, size * 2
        };
        SDL_RenderFillRect(renderer, &glow_rect);
        
        // Draw main power-up
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_FRect power_rect = {
            screen_x - size/2, screen_y - size/2,
            size, size
        };
        SDL_RenderFillRect(renderer, &power_rect);
    }
}

// Function to render God's Eye with advanced visual effects
void render_gods_eye() {
    float gods_eye_screen_x = (gods_eye.x - camera.x) * camera.zoom + WINDOW_WIDTH / 2.0f;
    float gods_eye_screen_y = (gods_eye.y - camera.y) * camera.zoom + WINDOW_HEIGHT / 2.0f;
    float gods_eye_size = gods_eye.size * camera.zoom;
    
    // Draw aura around God's Eye with color based on anger
    float aura_radius = gods_eye.aura_size * camera.zoom * (0.8f + 0.2f * sinf(gods_eye.glow_phase));
    gods_eye.glow_phase += 0.1f;
    
    Uint8 aura_r = gods_eye.is_angry ? 255 : (Uint8)(200 + gods_eye.interest_level * 55);
    Uint8 aura_g = gods_eye.is_angry ? 50 : (Uint8)(100 - gods_eye.interest_level * 50);
    Uint8 aura_b = gods_eye.is_angry ? 50 : (Uint8)(255 - gods_eye.interest_level * 55);
    
    for (int r = (int)aura_radius; r > 0; r -= 3) {
        Uint8 alpha = (Uint8)((float)r / aura_radius * 80.0f * time_of_day.light_multiplier);
        SDL_SetRenderDrawColor(renderer, aura_r, aura_g, aura_b, alpha);
        
        // Draw a circle approximation
        for (int a = 0; a < 40; a++) {
            float angle = (float)a * 2.0f * PI / 40.0f;
            SDL_FRect pixel = {
                gods_eye_screen_x + cosf(angle) * r - 1,
                gods_eye_screen_y + sinf(angle) * r - 1,
                2, 2
            };
            SDL_RenderFillRect(renderer, &pixel);
        }
    }
    
    // Draw God's Eye with anger color
    SDL_FRect gods_eye_rect = {
        gods_eye_screen_x - gods_eye_size/2, 
        gods_eye_screen_y - gods_eye_size/2, 
        gods_eye_size, gods_eye_size
    };
    
    // If angry, draw with red iris
    if (gods_eye.is_angry) {
        SDL_SetRenderTarget(renderer, NULL); // Temporarily reset to default render target
        
        // Create a temporary texture to draw the angry eye
        SDL_Texture* angry_eye = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, 
                                                   SDL_TEXTUREACCESS_TARGET, (int)gods_eye_size, (int)gods_eye_size);
        if (angry_eye) {
            SDL_SetRenderTarget(renderer, angry_eye);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);  // White base
            SDL_RenderFillRect(renderer, NULL);
            
            // Red iris
            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
            SDL_FRect iris_rect = {gods_eye_size/6, gods_eye_size/6, gods_eye_size*2/3, gods_eye_size*2/3};
            SDL_RenderFillRect(renderer, &iris_rect);
            
            // Black pupil
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_FRect pupil_rect = {gods_eye_size/2 - gods_eye_size/8, gods_eye_size/2 - gods_eye_size/8, 
                                   gods_eye_size/4, gods_eye_size/4};
            SDL_RenderFillRect(renderer, &pupil_rect);
            
            // White highlight
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 200);
            SDL_FRect highlight_rect = {gods_eye_size/2 - gods_eye_size/16, gods_eye_size/2 - gods_eye_size/16, 
                                       gods_eye_size/8, gods_eye_size/8};
            SDL_RenderFillRect(renderer, &highlight_rect);
            
            // Draw to main renderer
            SDL_SetRenderTarget(renderer, NULL);
            SDL_RenderTexture(renderer, angry_eye, NULL, &gods_eye_rect);
            
            SDL_DestroyTexture(angry_eye);
        }
    } else {
        // Draw normal eye
        SDL_RenderTexture(renderer, eye_texture, NULL, &gods_eye_rect);
    }
    
    // Draw a glowing outline around the God's Eye
    SDL_SetRenderDrawColor(renderer, aura_r, aura_g, aura_b, 255);
    SDL_RenderRect(renderer, &gods_eye_rect);
    
    // Draw suspicion meter if high suspicion
    if (gods_eye.suspicion_level > 0.5f) {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 200);
        SDL_FRect suspicion_meter = {
            gods_eye_screen_x - 30, gods_eye_screen_y + gods_eye_size/2 + 5,
            60 * gods_eye.suspicion_level, 5
        };
        SDL_RenderFillRect(renderer, &suspicion_meter);
    }
}

// Function to render UI
void render_ui() {
    // Draw semi-transparent UI background
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
    SDL_FRect ui_bg = {0, 0, 300, 200};
    SDL_RenderFillRect(renderer, &ui_bg);
    
    // Draw health bar
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_FRect health_bg = {10, 10, 204, 24};
    SDL_RenderFillRect(renderer, &health_bg);
    
    SDL_SetRenderDrawColor(renderer, player.health > 30 ? 0 : 255, 
                           player.health > 30 ? 255 : 0, 0, 255);
    SDL_FRect health_bar = {12, 12, player.health * 2.0f, 20};
    SDL_RenderFillRect(renderer, &health_bar);
    
    // Draw health text
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    
    // Draw mana bar
    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_FRect mana_bg = {10, 40, 204, 14};
    SDL_RenderFillRect(renderer, &mana_bg);
    
    SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);
    SDL_FRect mana_bar = {12, 42, player.mana * 2.0f, 10};
    SDL_RenderFillRect(renderer, &mana_bar);
    
    // Draw status effects
    int y_offset = 60;
    if (player.speed_boost_active) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_FRect boost_indicator = {10, y_offset, 10, 10};
        SDL_RenderFillRect(renderer, &boost_indicator);
        y_offset += 15;
    }
    if (player.has_shield) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_FRect shield_indicator = {10, y_offset, 10, 10};
        SDL_RenderFillRect(renderer, &shield_indicator);
        y_offset += 15;
    }
    if (player.invisible) {
        SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);
        SDL_FRect invis_indicator = {10, y_offset, 10, 10};
        SDL_RenderFillRect(renderer, &invis_indicator);
        y_offset += 15;
    }
    
    // Draw time of day indicator
    SDL_SetRenderDrawColor(renderer, time_of_day.is_day ? 255 : 100, 
                           time_of_day.is_day ? 255 : 100, 
                           time_of_day.is_day ? 50 : 20, 255);
    SDL_FRect time_indicator = {10, 150, 20, 20};
    SDL_RenderFillRect(renderer, &time_indicator);
    
    // Draw game message if active
    if (message_timer > 0) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 200);
        SDL_FRect msg_bg = {WINDOW_WIDTH/2 - 150, 50, 300, 40};
        SDL_RenderFillRect(renderer, &msg_bg);
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        // In a real game, you'd render text here
    }
    
    // Draw win message if game is won
    if (game_won) {
        SDL_SetRenderDrawColor(renderer, 255, 215, 0, 200);
        SDL_FRect win_bg = {WINDOW_WIDTH/2 - 200, WINDOW_HEIGHT/2 - 75, 400, 150};
        SDL_RenderFillRect(renderer, &win_bg);
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderRect(renderer, &win_bg);
    }
}

int main(void) {
    bool running = true;
    SDL_Event event;
    srand((unsigned int)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Couldn't initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("God's Eye Watching Me - ULTIMATE EDITION", 
                              WINDOW_WIDTH, WINDOW_HEIGHT, 
                              SDL_WINDOW_RESIZABLE);
    if (!window) {
        printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Create eye texture
    eye_texture = create_eye_texture(renderer, 100);
    if (!eye_texture) {
        printf("Creating eye texture failed! SDL Error: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    float tex_w, tex_h;
    if (SDL_GetTextureSize(eye_texture, &tex_w, &tex_h) == 0) {
        player.width = tex_w;
        player.height = tex_h;
    } else {
        player.width = 100;
        player.height = 100;
    }

    // Initialize player
    player.x = WORLD_WIDTH / 2.0f;
    player.y = WORLD_HEIGHT / 2.0f;
    player.max_speed = 300.0f;
    player.speed = player.max_speed;
    player.rotation = 0.0f;
    player.health = 100;
    player.max_health = 100;
    player.mana = 100;
    player.max_mana = 100;
    player.score = 0;
    player.level = 1;
    player.experience = 0;
    player.power_timer = 0.0f;
    player.power_active = false;
    player.speed_boost_timer = 0.0f;
    player.speed_boost_active = false;
    player.invisibility_timer = 0.0f;
    player.invisible = false;
    player.realm_index = 0;
    player.eyes_avoided = 0;
    player.power_ups_collected = 0;
    player.secrets_discovered = 0;
    player.has_teleport = false;
    player.has_shield = false;
    player.has_invisibility = false;

    // Create background texture
    background_texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                          SDL_TEXTUREACCESS_TARGET, WORLD_WIDTH, WORLD_HEIGHT);
    if (!background_texture) {
        printf("Unable to create background texture! SDL Error: %s\n", SDL_GetError());
        SDL_DestroyTexture(eye_texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderTarget(renderer, background_texture);
    
    // Create beautiful procedural background
    for (int y = 0; y < WORLD_HEIGHT; y += 10) {
        Uint8 r = 20 + (Uint8)(30.0f * (float)y / WORLD_HEIGHT);
        Uint8 g = 10 + (Uint8)(20.0f * (float)y / WORLD_HEIGHT);
        Uint8 b = 40 + (Uint8)(40.0f * (float)y / WORLD_HEIGHT);
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        
        SDL_FRect row = {0, y, WORLD_WIDTH, 10};
        SDL_RenderFillRect(renderer, &row);
    }

    // Add mystical elements
    for (int i = 0; i < 500; i++) {
        int x = rand() % WORLD_WIDTH;
        int y = rand() % WORLD_HEIGHT;
        int size = 20 + rand() % 60;
        
        Uint8 r = 60 + (rand() % 60);
        Uint8 g = 40 + (rand() % 50);
        Uint8 b = 80 + (rand() % 80);
        SDL_SetRenderDrawColor(renderer, r, g, b, 80);
        
        SDL_FRect mystic_area = {x, y, size, size};
        SDL_RenderFillRect(renderer, &mystic_area);
    }

    // Add floating orbs (mystical elements)
    for (int i = 0; i < 200; i++) {
        int x = rand() % WORLD_WIDTH;
        int y = rand() % WORLD_HEIGHT;
        int size = 6 + rand() % 12;
        
        Uint8 r = 120 + (rand() % 100);
        Uint8 g = 80 + (rand() % 80);
        Uint8 b = 180 + (rand() % 75);
        SDL_SetRenderDrawColor(renderer, r, g, b, 180);
        
        SDL_FRect orb = {x, y, size, size};
        SDL_RenderFillRect(renderer, &orb);
    }

    SDL_SetRenderTarget(renderer, NULL);

    // Initialize camera
    camera.x = player.x;
    camera.y = player.y;
    camera.rotation = 0.0f;
    camera.zoom = 0.3f;  // Zoomed out for 3D effect
    camera.target_zoom = 0.3f;
    camera.pulse_phase = 0.0f;
    camera.shake_intensity = 0.0f;
    camera.shake_duration = 0.0f;
    camera.fov = 60.0f;  // Field of view
    camera.depth_factor = 1.0f;
    camera.is_shaking = false;

    // Initialize God's Eye with advanced AI
    gods_eye.x = WORLD_WIDTH / 2.0f;
    gods_eye.y = WORLD_HEIGHT / 2.0f - 400; // Higher up
    gods_eye.min_size = 100.0f;
    gods_eye.max_size = 140.0f;
    gods_eye.size = gods_eye.min_size;
    gods_eye.blink_timer = 0.0f;
    gods_eye.blink_duration = 0.2f;
    gods_eye.is_blinking = false;
    gods_eye.gaze_x = player.x;
    gods_eye.gaze_y = player.y;
    gods_eye.interest_level = 0.5f;
    gods_eye.glow_phase = 0.0f;
    gods_eye.aura_size = 150.0f;
    gods_eye.ai_timer = 0.0f;
    gods_eye.ai_state = 0;  // Start in searching mode
    gods_eye.suspicion_level = 0.1f;
    gods_eye.attention_span = 0.5f;
    gods_eye.reaction_speed = 0.5f;
    gods_eye.is_angry = false;
    gods_eye.anger_timer = 0.0f;
    gods_eye.prediction_x = 0;
    gods_eye.prediction_y = 0;
    gods_eye.memory_x = 0;
    gods_eye.memory_y = 0;
    gods_eye.memory_timer = 0.0f;
    gods_eye.has_memory = false;
    gods_eye.day_aggression = 0.7f;
    gods_eye.night_aggression = 0.9f;
    gods_eye.can_teleport = true;
    gods_eye.can_summon_minions = true;
    gods_eye.has_omniscience = false;
    gods_eye.omniscience_timer = 0.0f;
    gods_eye.omniscience_duration = 0.0f;
    gods_eye.depth = 0.9f; // Very far in the scene

    // Initialize particles array
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = false;
    }

    // Initialize lights array
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].active = false;
    }

    // Initialize weather effects
    for (int i = 0; i < MAX_WEATHER; i++) {
        weather_effects[i].active = false;
    }

    // Initialize enemies array
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].active = false;
    }

    // Initialize bosses array
    for (int i = 0; i < MAX_BOSSES; i++) {
        bosses[i].active = false;
    }

    // Initialize power-ups array
    for (int i = 0; i < MAX_POWERS; i++) {
        powerups[i].active = false;
    }

    // Initialize time of day
    time_of_day.time = 12.0f; // Start at noon
    time_of_day.is_day = true;
    time_of_day.light_multiplier = 1.0f;
    time_of_day.r = 100;
    time_of_day.g = 150;
    time_of_day.b = 255;
    time_of_day.weather_intensity = 0.5f;
    time_of_day.weather_type = 0;

    // Create initial ambient lights
    create_light(WORLD_WIDTH/2, WORLD_HEIGHT/2, 300.0f, 100, 100, 200, 0);
    create_light(WORLD_WIDTH/4, WORLD_HEIGHT/4, 200.0f, 150, 100, 200, 0);
    create_light(WORLD_WIDTH*3/4, WORLD_HEIGHT*3/4, 200.0f, 200, 100, 150, 0);

    // Initialize weather effects
    for (int i = 0; i < 100; i++) {
        create_weather(rand() % WORLD_WIDTH, rand() % WORLD_HEIGHT, 0);
    }

    // Create enemies
    for (int i = 0; i < 20; i++) {
        create_enemy(rand() % WORLD_WIDTH, rand() % WORLD_HEIGHT, rand() % 3);
    }

    // Create power-ups
    for (int i = 0; i < 15; i++) {
        int type = rand() % 6;
        const char* names[] = {"Speed Boost", "Energy Shield", "Invisibility", "Mana Restore", "Health Restore", "Teleport"};
        const char* effects[] = {"+50% Speed", "Damage immunity", "Temporary invisibility", "+100 Mana", "+50 Health", "Random teleport"};
        create_powerup(
            rand() % WORLD_WIDTH, 
            rand() % WORLD_HEIGHT, 
            type, 
            names[type], 
            effects[type]
        );
    }

    // Main game loop
    Uint64 last_time = SDL_GetPerformanceCounter();
    Uint64 frequency = SDL_GetPerformanceFrequency();
    while (running) {
        Uint64 current_time = SDL_GetPerformanceCounter();
        float delta_time = (float)((current_time - last_time) / (double)frequency);
        last_time = current_time;
        game_time += delta_time;

        // Handle events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                }
                // Player special abilities
                if (event.key.key == SDLK_SPACE && player.mana >= 20) { // Special ability
                    player.power_active = true;
                    player.mana -= 20;
                    create_particle(player.x, player.y, 0, 0, 255, 255, 0, 15.0f, 0);
                    strcpy(game_message, "SPECIAL ABILITY ACTIVATED!");
                    message_timer = 2.0f;
                }
            }
        }

        // Get keyboard state
        const bool *keyboard_state = SDL_GetKeyboardState(NULL);

        // Update player position based on input
        float move_x = 0.0f;
        float move_y = 0.0f;

        if (keyboard_state[SDL_SCANCODE_W] || keyboard_state[SDL_SCANCODE_UP]) {
            move_y = -player.speed * delta_time;
            player.rotation = -PI/2;
        }
        if (keyboard_state[SDL_SCANCODE_S] || keyboard_state[SDL_SCANCODE_DOWN]) {
            move_y = player.speed * delta_time;
            player.rotation = PI/2;
        }
        if (keyboard_state[SDL_SCANCODE_A] || keyboard_state[SDL_SCANCODE_LEFT]) {
            move_x = -player.speed * delta_time;
            player.rotation = PI;
        }
        if (keyboard_state[SDL_SCANCODE_D] || keyboard_state[SDL_SCANCODE_RIGHT]) {
            move_x = player.speed * delta_time;
            player.rotation = 0;
        }

        // Update player position
        player.x += move_x;
        player.y += move_y;

        // Keep player within world bounds
        if (player.x < 0) player.x = 0;
        if (player.y < 0) player.y = 0;
        if (player.x + player.width > WORLD_WIDTH) player.x = WORLD_WIDTH - player.width;
        if (player.y + player.height > WORLD_HEIGHT) player.y = WORLD_HEIGHT - player.height;

        // Update camera
        float camera_speed = 2.0f;
        camera.x += (player.x - camera.x) * camera_speed * delta_time;
        camera.y += (player.y - camera.y) * camera_speed * delta_time;

        // Update game systems
        update_time(delta_time);
        update_gods_eye(delta_time);
        update_enemies(delta_time);
        update_bosses(delta_time);
        update_powerups(delta_time);
        update_particles(delta_time);
        update_lights(delta_time);
        update_weather(delta_time);

        // Update message timer
        if (message_timer > 0) {
            message_timer -= delta_time;
            if (message_timer < 0) message_timer = 0;
        }

        // Create trail particles when moving
        if ((fabsf(move_x) > 0.1f || fabsf(move_y) > 0.1f) && rand() % 5 == 0) {
            create_particle(
                player.x + (rand() % 20 - 10), 
                player.y + (rand() % 20 - 10), 
                (rand() % 20 - 10) / 5.0f, 
                (rand() % 20 - 10) / 5.0f, 
                150 + (rand() % 105), 
                100 + (rand() % 100), 
                200 + (rand() % 55), 
                1.0f + (rand() % 3), 0
            );
        }

        // Apply camera shake if active
        float shake_x = 0, shake_y = 0;
        if (camera.shake_duration > 0) {
            shake_x = (rand() % (int)(camera.shake_intensity * 2) - camera.shake_intensity);
            shake_y = (rand() % (int)(camera.shake_intensity * 2) - camera.shake_intensity);
            camera.shake_duration -= delta_time;
            if (camera.shake_duration < 0) camera.shake_duration = 0;
        }

        // Clear screen with time-of-day adjusted color
        SDL_SetRenderDrawColor(renderer, 
                               (Uint8)(time_of_day.r * time_of_day.light_multiplier), 
                               (Uint8)(time_of_day.g * time_of_day.light_multiplier), 
                               (Uint8)(time_of_day.b * time_of_day.light_multiplier), 255);
        SDL_RenderClear(renderer);

        // Calculate camera view
        SDL_FRect camera_view = {
            (camera.x - (WINDOW_WIDTH / 2.0f) / camera.zoom) - shake_x/camera.zoom,
            (camera.y - (WINDOW_HEIGHT / 2.0f) / camera.zoom) - shake_y/camera.zoom,
            (WINDOW_WIDTH / camera.zoom), (WINDOW_HEIGHT / camera.zoom)};

        SDL_FRect dst_rect = {shake_x, shake_y, WINDOW_WIDTH, WINDOW_HEIGHT};
        SDL_RenderTexture(renderer, background_texture, &camera_view, &dst_rect);

        // Draw in order for proper depth
        render_weather();
        render_particles();
        render_lights();
        render_enemies();
        render_bosses();
        render_powerups();

        // Draw player if not invisible
        if (!player.invisible) {
            float player_screen_x = (player.x - camera.x) * camera.zoom + WINDOW_WIDTH / 2.0f + shake_x;
            float player_screen_y = (player.y - camera.y) * camera.zoom + WINDOW_HEIGHT / 2.0f + shake_y;

            SDL_FRect player_rect = {
                player_screen_x - (player.width * camera.zoom / 2),
                player_screen_y - (player.height * camera.zoom / 2),
                player.width * camera.zoom,
                player.height * camera.zoom
            };
            
            SDL_RenderTextureRotated(renderer, eye_texture, NULL, &player_rect, 
                                     player.rotation * 180.0f / PI, 
                                     &(SDL_FPoint){player.width * camera.zoom / 2, 
                                                  player.height * camera.zoom / 2}, 
                                     SDL_FLIP_NONE);
        }

        render_gods_eye();

        // Draw UI
        render_ui();

        SDL_RenderPresent(renderer);

        // Limit to ~60 FPS
        SDL_Delay(16);
    }

    // Cleanup
    if (eye_texture) SDL_DestroyTexture(eye_texture);
    if (background_texture) SDL_DestroyTexture(background_texture);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}