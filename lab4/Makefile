PROG = lab4

SRCS = lab4.c mouse.c

CFLAGS += -pedantic -DLAB4
CFLAGS += -I../lab2

DPADD += ${LIBLCF}

LDADD += -L../lab2 -Wl,--whole-archive -ltimer -Wl,--no-whole-archive -llcf

.include <minix.lcom.mk>
