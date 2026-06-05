#include "controller/level_controller.h"
#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"
#include "controller/state.h"
#include <stdlib.h>
#include <math.h>

static double spawn_seconds_counter = 0.0;

void (reset_level_time)() {
    LevelState *ls = get_level_state();
    ls->time_left = 120;
}

void (decrement_level_time)() {
    LevelState *ls = get_level_state();
    if (ls->time_left > 0) {
        ls->time_left--;
    }
}

void (reset_level_score)() {
    LevelState *ls = get_level_state();
    ls->score = 0;
}

void (increment_level_score)(int points) {
    LevelState *ls = get_level_state();
    ls->score += points;
}

int (check_collision)(double x1, double y1, int w1, int h1, double x2, double y2, int w2, int h2) {
    return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
}

int (check_target_target_collision)(Target *t1, Target *t2) {
    return check_collision(t1->x, t1->y, t1->width, t1->height, t2->x, t2->y, t2->width, t2->height);
}

int (check_bullet_target_collision)(Bullet *b, Target *t) {
    double speed = sqrt(b->vx * b->vx + b->vy * b->vy);
    double dir_x = (speed != 0) ? (b->vx / speed) : 0;
    double dir_y = (speed != 0) ? (b->vy / speed) : 0;
    
    double visual_bullet_length = 20.0;
    
    double tip_x = b->x + dir_x * (visual_bullet_length / 2.0);
    double tip_y = b->y + dir_y * (visual_bullet_length / 2.0);    
    
    double target_center_x = t->x + (t->width / 2.0);
    double target_center_y = t->y + (t->height / 2.0);
    double hit_radius = 70.0;
    if (t->type == TARGET_WALKER) {
        hit_radius = 35.0;
    } else if (t->type == TARGET_HEAVY) {
        hit_radius = 110.0;
    }

    double dx = tip_x - target_center_x;
    double dy = tip_y - target_center_y;
    double distance = sqrt(dx * dx + dy * dy);
    
    return (distance <= hit_radius);
}

void (check_all_collisions)() {
    Target *targets = get_targets();
    Bullet *bullets = get_bullets();
    LevelState *ls = get_level_state();

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) continue;

        for (int j = 0; j < MAX_TARGETS; j++) {
            if (!targets[j].active) continue;           
            if (targets[j].hit) continue; 

            if (check_bullet_target_collision(&bullets[i], &targets[j])) {
                bullets[i].active = false;  
                targets[j].hp--; 

                if (targets[j].hp <= 0) {
                    targets[j].hit = true;  
                    
                    if (targets[j].type == TARGET_WALKER) {
                        targets[j].anim.cur_pixamp = 1;
                    } 
                    else if (targets[j].type == TARGET_HEAVY) {
                        targets[j].anim = get_explosion_sprite();
                        targets[j].anim.cur_pixamp = 0;
                        targets[j].anim_ticks = 0;
                    }

                    if (bullets[i].is_local) {
                        increment_level_score(targets[j].score_value);
                    } else {
                        ls->score_opp += targets[j].score_value; 
                    }
                } else {
                    targets[j].flash_ticks = 10;
                }

                break;
            }
        }
    }
}

void (spawn_target)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    int min_x = 50;
    int max_x = screen_width - 50;
    int min_y = 150;
    int max_y = screen_height - 300;

    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (!targets[i].active) {
            
            int random_type = 0;
            LevelState *ls = get_level_state();

            if (ls->is_multiplayer) {
                random_type = rand() % 3;
            } 
            else {
                if (ls->level == 1) {
                    random_type = 0; 
                } 
                else if (ls->level == 2) {
                    random_type = rand() % 2;
                } 
                else {
                    random_type = rand() % 3;
                }
            }

            if (random_type == 0) {
                targets[i].anim = get_asteroid_sprite();
                targets[i].score_value = 50;
                targets[i].type = TARGET_NORMAL;
                targets[i].hp = 1;
            } 
            else if (random_type == 1) {
                targets[i].anim = get_laser_sprite(); 
                targets[i].score_value = 500;
                targets[i].type = TARGET_WALKER;
                targets[i].hp = 1; 
            } 
            else {
                targets[i].anim = get_moon_sprite();   
                targets[i].score_value = 300;
                targets[i].type = TARGET_HEAVY;
                targets[i].hp = 3; 
            }

            targets[i].anim.cur_pixamp = 0;
            targets[i].anim_ticks = 0;
            targets[i].flash_ticks = 0; 
            targets[i].active = true;
            targets[i].hit = false;
            targets[i].spawn_time = get_target_spawn_time();
            targets[i].dispawn_time = get_target_dispawn_time();
            targets[i].time_left = targets[i].dispawn_time;

            targets[i].width = targets[i].anim.pixmaps[0].img.width;
            targets[i].height = targets[i].anim.pixmaps[0].img.height;

            if (targets[i].type == TARGET_WALKER) {
                targets[i].x = min_x;
                targets[i].y = (double)(rand() % (max_y - min_y + 1) + min_y);
                targets[i].vx = 1.0; 
                targets[i].vy = 0.0; 
                targets[i].speed = get_target_speed() * 3.0;
            } else {
                targets[i].x = (double)(rand() % (max_x - min_x + 1) + min_x);
                targets[i].y = (double)(rand() % (max_y - min_y + 1) + min_y);
                double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;
                targets[i].vx = cos(angle);
                targets[i].vy = sin(angle);
                targets[i].speed = get_target_speed();
            }
            break;
        }    
    }
}

void (reset_targets)() {
    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        targets[i].active = 0;
    }

    spawn_seconds_counter = 0.0;
    spawn_target();
}

void (update_targets)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    int min_x = 50;
    int max_x = screen_width - 50;
    int top_bound = 150;
    int bottom_bound = screen_height - 300;

    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {        
            if (!targets[i].hit) { 
                targets[i].x += targets[i].vx * targets[i].speed;
                targets[i].y += targets[i].vy * targets[i].speed;
            }

            if (targets[i].flash_ticks > 0) {
                targets[i].flash_ticks--;
            }
        }
    }

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {        
            if (!targets[i].hit) {
                if (targets[i].type == TARGET_HEAVY) {
                    targets[i].anim_ticks++;
                    if (targets[i].anim_ticks > 3) {
                        targets[i].anim_ticks = 0;
                        targets[i].anim.cur_pixamp = (targets[i].anim.cur_pixamp + 1) % targets[i].anim.no_pixamps;
                    }
                } 
                else {
                    targets[i].anim.cur_pixamp = 0;
                    targets[i].anim_ticks = 0;
                }
            } 
            else {
                targets[i].anim_ticks++;
                if (targets[i].anim_ticks > 10) { 
                    targets[i].anim_ticks = 0;
                    targets[i].anim.cur_pixamp++; 
                    
                    if (targets[i].anim.cur_pixamp >= targets[i].anim.no_pixamps) {
                        targets[i].active = false; 
                        targets[i].hit = false;   
                    }
                }
            }
        }
    }

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            if (targets[i].type == TARGET_WALKER) {
                if (targets[i].vx > 0 && targets[i].x >= screen_width) {
                    targets[i].active = false;
                }
                else if (targets[i].vx < 0 && targets[i].x + targets[i].width <= 0) {
                    targets[i].active = false;
                }
            } else {
                if (targets[i].x < min_x) {
                    targets[i].x = min_x;
                    targets[i].vx = -targets[i].vx;
                }
                else if (targets[i].x + targets[i].width > max_x) {
                    targets[i].x = max_x - targets[i].width;
                    targets[i].vx = -targets[i].vx;
                }

                if (targets[i].y < top_bound) {
                    targets[i].y = top_bound;
                    targets[i].vy = -targets[i].vy;
                }
                else if (targets[i].y + targets[i].height > bottom_bound) {
                    targets[i].y = bottom_bound - targets[i].height;
                    targets[i].vy = -targets[i].vy;
                }
            }
        }
    }

    // 4. Decrement lifespan and handle spawning (every tick/frame using time delta)
    double time_delta = 1.0 / sys_hz();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            targets[i].time_left -= time_delta;
            if (targets[i].time_left <= 0.0) {
                targets[i].active = 0;
            }
        }
    }

    spawn_seconds_counter += time_delta;
    if (spawn_seconds_counter >= get_target_spawn_time()) {
        spawn_target();
        spawn_seconds_counter = 0.0;
    }
}

void (reset_bullets)() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        get_bullets()[i].active = 0;
    }
}

static double fire_cooldown = 0.0;

void (update_bullets)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    double time_delta = 1.0 / sys_hz();

    if (fire_cooldown > 0.0) {
        fire_cooldown -= time_delta;
    }

    Bullet *bullets = get_bullets();
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].x += bullets[i].vx;
            bullets[i].y += bullets[i].vy;

            double speed = sqrt(bullets[i].vx * bullets[i].vx + bullets[i].vy * bullets[i].vy);
            bullets[i].traveled_distance += speed;

            if (bullets[i].traveled_distance >= bullets[i].max_distance) {
                bullets[i].active = false;
                continue;
            }

            bullets[i].anim_ticks++;
            if (bullets[i].anim_ticks > 5) {
                bullets[i].anim_ticks = 0;
                bullets[i].anim.cur_pixamp = (bullets[i].anim.cur_pixamp + 1) % bullets[i].anim.no_pixamps;
            }

            if (bullets[i].x < 0 || bullets[i].x > screen_width || 
                bullets[i].y < 0 || bullets[i].y > screen_height) {
                bullets[i].active = false;
            }
        }
    }
}

void (fire_cannon)() {
    if (fire_cooldown > 0.0) return;

    Bullet *bullets = get_bullets();
    LevelState *ls = get_level_state();
    GameState *gs = get_game_state();

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].active = true;
            bullets[i].is_local = 1;

            double base_x = 520.0; 
            if (ls->is_multiplayer) {
                base_x = (ls->player_id == 1) ? 320.0 : 720.0;
            }

            double cx = base_x + (get_cannon1_sprite().img.width / 2.0);
            double cy = 730.0 + (get_cannon1_sprite().img.height / 2.0);
            
            double barrel_length = get_cannon1_sprite().img.width / 2.0; 
            bullets[i].x = cx + barrel_length * cos(ls->cannon_angle);
            bullets[i].y = cy + barrel_length * sin(ls->cannon_angle);

            double speed = 8.0; 
            bullets[i].vx = speed * cos(ls->cannon_angle);
            bullets[i].vy = speed * sin(ls->cannon_angle);

            int crosshair_w = get_crosshair_sprite().img.width;
            int crosshair_h = get_crosshair_sprite().img.height;
            double target_x = gs->mouse_x + (crosshair_w / 2.0); 
            double target_y = gs->mouse_y + (crosshair_h / 2.0);

            double dx = target_x - cx;
            double dy = target_y - cy;

            bullets[i].max_distance = sqrt(dx * dx + dy * dy);
            bullets[i].traveled_distance = 0.0;

            bullets[i].anim = get_bullet_blue_sprite(); 
            bullets[i].anim.cur_pixamp = 0;
            bullets[i].anim_ticks = 0;

            fire_cooldown = 0.4; 
            break;
        }
    }
}

void (fire_cannon_opp)(uint16_t target_x, uint16_t target_y) {
    Bullet *bullets = get_bullets();
    LevelState *ls = get_level_state();

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i].active = true;
            bullets[i].is_local = 0;

            double base_x = (ls->player_id == 1) ? 720.0 : 320.0;
            double cx = base_x + (get_cannon2_sprite().img.width / 2.0);
            double cy = 730.0 + (get_cannon2_sprite().img.height / 2.0);
            
            double dx = target_x - cx;
            double dy = target_y - cy;
            ls->cannon_angle_opp = atan2(dy, dx);

            double barrel_length = get_cannon2_sprite().img.width / 2.0; 
            bullets[i].x = cx + barrel_length * cos(ls->cannon_angle_opp);
            bullets[i].y = cy + barrel_length * sin(ls->cannon_angle_opp);

            double speed = 8.0; 
            bullets[i].vx = speed * cos(ls->cannon_angle_opp);
            bullets[i].vy = speed * sin(ls->cannon_angle_opp);

            bullets[i].max_distance = sqrt(dx * dx + dy * dy);
            bullets[i].traveled_distance = 0.0;

            bullets[i].anim = get_bullet_red_sprite(); 
            bullets[i].anim.cur_pixamp = 0;
            bullets[i].anim_ticks = 0;
            break;
        }
    }
}
