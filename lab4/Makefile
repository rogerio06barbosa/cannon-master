PROG = lab4

SRCS = lab4.c mouse.c kbc.c 

CFLAGS += -pedantic -DLAB4
CFLAGS += -I../lab2

DPADD += ${LIBLCF}
LDADD += -llcf

LDFLAGS += -L../lab2
LDADD += -Wl,--whole-archive -ltimer -Wl,--no-whole-archive

.include <minix.lcom.mk>
