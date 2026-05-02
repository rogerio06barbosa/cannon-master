PROG = lab5

SRCS = lab5.c graphics.c

CFLAGS += -pedantic -DLAB5
CFLAGS += -I../lab2 -I../lab3

LDFLAGS += -L../lab2 -L../lab3

DPADD += ${LIBLCF}
LDADD += -llcf

LDADD += -Wl,--whole-archive -ltimer -Wl,--no-whole-archive
LDADD += ../lab3/keyboard.o ../lab3/kbc.o

.include <minix.lcom.mk>
