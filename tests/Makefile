
# General help
help:
	@ cat Makefile | grep '^[a-z][a-z\-]*' -B 1 | cut -d ':' -f1


#TESTS := static-tests unit-tests cli-tests python-tests
# Static test currently excluded. Also, image-tests unimplemented.
TESTS := unit-tests cli-tests python-tests

.PHONY: tests ${TESTS}

# Run all the tests
tests: ${TESTS}

# Handler
${TESTS}:
	@echo "=== $@ ==="
	$(MAKE) -C $@ tests
	@echo

# Retrieve or generate test data. All options: run "make help" in directory ./data
get-data:
	cd data; make get-data

# Retrieve maps. All options: run "make help" in directory ./data
get-maps:
	cd data; make get-maps
