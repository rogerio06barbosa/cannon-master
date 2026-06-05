/**
 * @file leaderboard.h
 * @brief Definition and management of the game's leaderboard.
 * * Handles loading, saving, displaying, and updating the top scores.
 */

#ifndef _LCOM_LEADERBOARD_H_
#define _LCOM_LEADERBOARD_H_

#include <lcom/lcf.h>

#define MAX_LEADERBOARD_ENTRIES 10     /**< @brief Maximum number of entries kept in the leaderboard */
#define MAX_NAME_LEN 16                /**< @brief Maximum length of a player's name */
#define SCORES_FILE "../../scores.txt" /**< @brief File path used to save and load the scores */

/**
 * @brief Struct representing a single leaderboard entry.
 */
typedef struct {
    char name[MAX_NAME_LEN + 1]; /**< @brief Player's name (null-terminated) */
    int score;                   /**< @brief Player's score */
} LeaderboardEntry;

/**
 * @brief Struct representing the full leaderboard.
 */
typedef struct {
    LeaderboardEntry entries[MAX_LEADERBOARD_ENTRIES]; /**< @brief Array of leaderboard entries */
    int count;                                         /**< @brief Current number of valid entries */
} Leaderboard;

/**
 * @brief Loads the scores from the file into memory.
 */
void leaderboard_load();

/**
 * @brief Inserts a new score into the leaderboard.
 * * The list is automatically sorted and keeps only the top MAX_LEADERBOARD_ENTRIES.
 * * @param name The player's name.
 * @param score The player's achieved score.
 */
void leaderboard_insert(const char *name, int score);

/**
 * @brief Saves the current leaderboard from memory to the file.
 */
void leaderboard_save();

/**
 * @brief Gets a pointer to the internal leaderboard state.
 * * @return Pointer to the Leaderboard structure.
 */
Leaderboard* get_leaderboard();

/**
 * @brief Draws the leaderboard on the screen.
 */
void draw_leaderboard();

#endif /* _LCOM_LEADERBOARD_H_ */
