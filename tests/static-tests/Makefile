
# Static code analysis tests
# src is a symlink to ../../src (the main rack source tree)

SRCDIR := src

# Main source subdirectories to check
# SRC_SUBDIRS := drain fmi hi5 main odim product radar
SRC_SUBDIRS := drain hi5 main odim product radar

# Log directory for results
LOGDIR := log

# --- cppcheck ---
CPPCHECK       := cppcheck
CPPCHECK_FLAGS := \
    --std=c++17 \
    --enable=warning,style,performance,portability \
    --suppress=missingIncludeSystem \
    -I $(SRCDIR) \
    -j 4

CPPCHECK_LOG := $(LOGDIR)/cppcheck.log

# Extend CHECKS to add more tools (e.g. clang-tidy)
CHECKS := cppcheck

.PHONY: help tests $(CHECKS)

# General help
help:
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1

# Run all static checks
tests: $(CHECKS)

# cppcheck: static analysis — results go to log, exit always 0 (report mode)
# To fail on findings, add: --error-exitcode=1
cppcheck: | $(LOGDIR)
	@echo "=== $@ ==="
	$(CPPCHECK) $(CPPCHECK_FLAGS) $(addprefix $(SRCDIR)/, $(SRC_SUBDIRS)) 2>&1 | tee $(CPPCHECK_LOG)
	@echo "Report: $(CPPCHECK_LOG)"

$(LOGDIR):
	mkdir -p $@
