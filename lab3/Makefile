PROG=lab3

SRCS = lab3.c kbc.c utils.c

CFLAGS += -pedantic -DLAB3

DPADD += ${LIBLCF}
LDADD += -llcf

.include <minix.lcom.mk>

CFLAGS += -I../lab2       # Specify directories to the compiler to search for header files
                          # This is not needed if you included them in the `libtimers.a` archive

LDADD += -llcf -L../lab2  # Tell the compiler to look in the lab2 directory for libraries
LDADD += -ltimer          # Link the library named libtimers.a
