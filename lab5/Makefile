PROG = lab5

SRCS = lab5.c graphics.c

CFLAGS += -pedantic -DLAB4
CFLAGS += -I../lab2 -I../lab3

DPADD += ${LIBLCF}
LDADD += -llcf

LDFLAGS += -L../lab2
LDADD += -Wl,--whole-archive -ltimer -Wl,--no-whole-archive

LDFLAGS += -L../lab3
LDADD += -Wl,--whole-archive -ltimer -Wl,--no-whole-archive

.include <minix.lcom.mk>
