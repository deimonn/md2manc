.POSIX:
.SUFFIXES: .1 .1.md

# project version
VERSION = 0.2.0
# date that documentation should report
DATE = $$(date +%Y-%m-%d)

# enable or disable building and linking with raisetrace; set to 0 to disable
RAISETRACE = 1
# whether to generate an HTML report when compiling coverage
HTML_REPORT = 1

# install prefix
PREFIX = /usr/local
# directory to install binaries to
BINDIR = $(PREFIX)/bin
# directory to install manpages to
MANDIR = $(PREFIX)/share/man

# fake root to prepend to the prefix for staged installs; not included in
# any generated files, only used for creating directories and copying files
DESTDIR =

# c compiler
CC = c99
# archive tool
AR = ar

# c compilation flags; override without -W* if compiler does not support warning
# flags
CFLAGS = -g -O0 -Wall -Wextra -Wpedantic -Wvla
# archive creation flags
ARFLAGS = rcs
# c preprocessing flags; if overriding this, make sure to include the original
# flags or the build may break
CPPFLAGS = -D_POSIX_C_SOURCE=200809L -D_PROGRAM_VERSION=\"$(VERSION)\" \
           -D_HAS_RAISETRACE=$(RAISETRACE)
# c linkage flags
LDFLAGS =
# library dependencies to link
LDLIBS = -lmd4c $$([ $(RAISETRACE) = 1 ] && echo -lraisetrace -lbacktrace)

# object list
OBJS = block.o diagnostic.o main.o span.o text.o
# manpage list
DOCS = md2manc.1

all: compile_flags.txt md2manc $(DOCS)

install:
	mkdir -p $(DESTDIR)$(BINDIR)
	cp -f md2manc $(DESTDIR)$(BINDIR)

	mkdir -p $(DESTDIR)$(MANDIR)/man1
	cp -f $(DOCS) $(DESTDIR)$(MANDIR)/man1

uninstall:
	-cd $(DESTDIR)$(BINDIR) && rm -f md2manc
	-cd $(DESTDIR)$(MANDIR)/man1 && rm -f $(DOCS)

check:
	md2manc --no-comment test_basic_conv.md | diff -b - test_basic_conv.out

clean:
	-rm -f compile_flags.txt md2manc entities.c entities.o $(OBJS) $(DOCS)
	-rm -f app.info *.gcno *.gcda $(TESTS)
	-rm -rf html_report/

cov:
	lcov -c -d . -o app.info
	[ $(HTML_REPORT) = 1 ] && genhtml app.info -o html_report

format:
	sh check_format.sh

.c.o:
	$(CC) -c $(CFLAGS) $(CPPFLAGS) -o $@ $<
.1.md.1:
	./md2manc -d "$(DATE)" -S "md2manc $(VERSION)" $< > $@

block.o: block.h diagnostic.h
diagnostic.o: diagnostic.h
main.o: block.h diagnostic.h span.h text.h optparse.h
span.o: span.h diagnostic.h
text.o: text.h block.h diagnostic.h entities.h span.h

$(DOCS): md2manc

compile_flags.txt:
	echo -xc -std=c99 $(CFLAGS) $(CPPFLAGS) | tr " " "\n" > $@
	echo -Wno-empty-translation-unit >> $@

entities.c: entities.json generate_named_entities.py
	python generate_named_entities.py entities.json > $@

md2manc: $(OBJS) entities.o
	$(CC) $(LDFLAGS) -o $@ $(OBJS) entities.o $(LDLIBS)
