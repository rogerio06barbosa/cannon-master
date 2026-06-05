#ifndef _LCOM_LEADERBOARD_H_
#define _LCOM_LEADERBOARD_H_

#include <lcom/lcf.h>

#define MAX_LEADERBOARD_ENTRIES 10
#define MAX_NAME_LEN 16
#define SCORES_FILE "../../scores.txt"

typedef struct {
    char name[MAX_NAME_LEN + 1];
    int score;
} LeaderboardEntry;

typedef struct {
    LeaderboardEntry entries[MAX_LEADERBOARD_ENTRIES];
    int count;
} Leaderboard;

/* Carrega scores do ficheiro para memória */
void leaderboard_load();

/* Insere um novo score (ordena e limita a MAX_LEADERBOARD_ENTRIES) */
void leaderboard_insert(const char *name, int score);

void leaderboard_save();

/* Devolve ponteiro para o estado interno */
Leaderboard* get_leaderboard();

/* Desenha a leaderboard no ecrã */
void draw_leaderboard();

#endif /* _LCOM_LEADERBOARD_H_ */
