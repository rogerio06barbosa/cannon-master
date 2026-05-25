# name of the program (Minix service)
PROG=proj

# 1. Indica ao compilador onde procurar os ficheiros .c 
# (Procura na pasta atual para o main.c e na pasta source para os restantes)
.PATH.c: . ./source

# 2. Ficheiros de código-fonte a compilar
SRCS = main.c graphics.c int.c kbc.c keyboard.c mouse.c rtc.c timer.c utils.c state.c

# 3. Flags de compilação
# O "-I./include" é CRÍTICO aqui: diz ao compilador para procurar os .h na pasta include!
CFLAGS += -pedantic -I./include

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF}
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>