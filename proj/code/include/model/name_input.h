#ifndef _LCOM_NAME_INPUT_H_
#define _LCOM_NAME_INPUT_H_

#include <lcom/lcf.h>
#include "model/leaderboard.h"

/* Reinicia o buffer de input (chamar antes de mostrar o ecrã) */
void name_input_reset();

/* Processa um scancode — devolve 1 quando o nome está confirmado */
int name_input_handle_key(uint8_t scancode);

/* Devolve o nome */
const char* name_input_get();

/* Desenha o ecrã de introdução de nome */
void draw_name_input(int score);

#endif /* _LCOM_NAME_INPUT_H_ */
