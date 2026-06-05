# name of the program (Minix service)
PROG=proj

# 1. Indica ao compilador onde procurar os ficheiros .c 
.PATH.c: . ./source ./source/model ./source/controller ./serial_port

# 2. Ficheiros de código-fonte a compilar
SRCS = main.c state.c menu.c menu_controller.c pause.c pause_controller.c assets.c font.c level.c level_controller.c leaderboard.c name_input.c target.c bullet.c serial_port.c 

# 3. Flags de compilação
# ADICIONADO: O -I../shared diz ao compilador para procurar os .h dos drivers lá!
# (Muda o "../shared" para o nome real da pasta onde estão os .h dos teus drivers)
CFLAGS += -pedantic -I./include -I../../lab1 -I../../lab2 -I../../lab3 -I../../lab4 -I../../lab5 -I./serial_port

# 4. Flags de Linker
# ADICIONADO: O -L diz ao linker ONDE procurar as tuas bibliotecas (o ficheiro .a)
# Se o libdrivers.a estiver na MESMA pasta do Makefile, usa "-L."
# Se estiver na pasta partilhada, usa "-L../shared"
LDFLAGS += -L. 

# list of library dependencies
DPADD += ${LIBLCF} ${LIBMATH} libdrivers.a
LDADD += -llcf -lm -ldrivers

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
