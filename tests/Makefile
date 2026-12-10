
# General help
help:
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1


#TESTS := static-tests unit-tests cli-tests python-tests
# Static test currently excluded. Also, image-tests unimplemented.
TESTS := unit-tests unit-tests-rack cli-tests python-tests

# Not part of the routine run: experimental and not yet streamlined programs (run explicitly: make unit-tests-extra)
EXTRA_TESTS := unit-tests-extra

.PHONY: tests ${TESTS} ${EXTRA_TESTS}

# Run all the tests
tests: ${TESTS}

# Handler
${TESTS} ${EXTRA_TESTS}:
	@echo "=== $@ ==="
	$(MAKE) -C $@ tests
	@echo

# Retrieve or generate test data. All options: run "make help" in directory ./data
get-data:
	cd data; make get-data

# Retrieve maps. All options: run "make help" in directory ./data
get-maps:
	cd data; make get-maps
