.POSIX:
.SUFFIXES: .1 .1.md

# project version
VERSION = 0.4.0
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
# md2manc binary to use to generate man pages; defaults to built binary
MD2MANC = ./md2manc

# lcov invocation
LCOV = lcov
# genhtml invocation
GENHTML = genhtml

# c compilation flags
CFLAGS = -O2 -DNDEBUG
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
OBJS = block.o diagnostic.o highlight_c.o highlight_usage.o main.o roff.o \
       span.o text.o
# manpage list
DOCS = md2manc.1

all: md2manc $(DOCS)

install:
	mkdir -p $(DESTDIR)$(BINDIR)
	cp -f md2manc $(DESTDIR)$(BINDIR)

	mkdir -p $(DESTDIR)$(MANDIR)/man1
	cp -f $(DOCS) $(DESTDIR)$(MANDIR)/man1

uninstall:
	-cd $(DESTDIR)$(BINDIR) && rm -f md2manc
	-cd $(DESTDIR)$(MANDIR)/man1 && rm -f $(DOCS)

check: md2manc
	./md2manc --no-comment test_basic_conv.md \
		| diff -b - test_basic_conv.out
	./md2manc --no-comment test_block_nesting.md \
		| diff -b - test_block_nesting.out
	./md2manc --no-comment test_heading_link.md 2>/dev/null \
		| diff -b - test_heading_link.out
	./md2manc --no-comment test_highlight_c.md \
		| diff -b - test_highlight_c.out
	./md2manc --no-comment test_highlight_usage.md \
		| diff -b - test_highlight_usage.out
	./md2manc --no-comment test_span_nesting.md \
		| diff -b - test_span_nesting.out

clean:
	-rm -f md2manc md2manc.exe entities.c entities.o app.info *.gcno *.gcda
	-rm -f $(OBJS) $(DOCS) $(TESTS)
	-rm -rf html_report/

cov:
	$(LCOV) -c -d . -o app.info
	[ $(HTML_REPORT) = 0 ] || $(GENHTML) -o html_report app.info

flags:
	echo -xc -std=c99 $(CFLAGS) $(CPPFLAGS) | tr " " "\n" > compile_flags.txt
	echo -Wno-empty-translation-unit >> compile_flags.txt

format:
	sh check_format.sh

.c.o:
	$(CC) -c $(CFLAGS) $(CPPFLAGS) -o $@ $<
.1.md.1:
	$(MD2MANC) -d "$(DATE)" -S "md2manc $(VERSION)" $< > $@

$(OBJS) entities.o: md2manc.h
$(DOCS): md2manc
main.o: optparse.h

entities.c: entities.json generate_named_entities.py
	python generate_named_entities.py entities.json > $@

md2manc: $(OBJS) entities.o
	$(CC) $(LDFLAGS) -o $@ $(OBJS) entities.o $(LDLIBS)
