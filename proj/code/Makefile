# name of the program (Minix service)
PROG=proj

# 1. Indica ao compilador onde procurar os ficheiros .c 
# SOLUÇÃO: Adicionámos "./source/model" ao caminho de busca!
.PATH.c: . ./source ./source/model ./source/controller

# 2. Ficheiros de código-fonte a compilar
# SOLUÇÃO: Mudámos "model/menu.c" para apenas "menu.c"
SRCS = main.c graphics.c int.c kbc.c keyboard.c mouse.c rtc.c timer.c utils.c state.c menu.c assets.c font.c level.c level_controller.c leaderboard.c name_input.c

# 3. Flags de compilação
# O "-I./include" é CRÍTICO aqui: diz ao compilador para procurar os .h na pasta include!
CFLAGS += -pedantic -I./include

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF} ${LIBMATH}
LDADD += -llcf -lm

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>