PROG = lab3

SRCS = lab3.c kbc.c keyboard.c

CFLAGS += -pedantic -DLAB3
CFLAGS += -I../lab2

DPADD += ${LIBLCF}

LDADD += -L../lab2 -Wl,--whole-archive -ltimer -Wl,--no-whole-archive -llcf

.include <minix.lcom.mk>
