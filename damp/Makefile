# Damp-in-Cpp2 experiments on the cppfront fork. tup builds; make sequences what tup can't own.
#
#   make                  build cppfront, refresh source/reflect.h, build and run every experiment,
#                         then check the regression lowering  (the final check)
#   make build            tup only: cppfront, then the experiments (lowered, compiled, run) and the
#                         freestanding checks of cpp2util.h (Tupfile.lua)
#   make lowering         lower regression-tests/ and diff against test-results/; what changed must compile
#   make lowering-update  take the changed lowerings as expected, once the diff shows only what you meant
#   make compiledb        compile_commands.json at the repo root, for clangd
#
# The experiments are damp/*.cpp2 and damp/*.h2, and damp/freestanding/*.cpp2, which only the
# freestanding checks build; their lowering is in damp/build/.
# On Windows run make from PowerShell or cmd, not Git Bash (as in Damp's AGENTS.md).

.PHONY: all build damp-rev reflect lowering lowering-update compiledb

TUP := tup --quiet --no-environ-check
CPPFRONT := build/cppfront.exe

# The tup root is the repo root, so tup tracks cppfront's own sources.
ifeq ($(wildcard ../.tup),)
$(info [make] no tup database; running tup init at the repo root)
$(shell cd .. && tup init > /dev/null)
endif

-include ../tup.config
GXX := $(if $(CONFIG_COMPILER_PATH),$(CONFIG_COMPILER_PATH)/g++,g++)
DAMP_INC := $(if $(CONFIG_DAMP_INC),$(CONFIG_DAMP_INC),../../damp/inc)

all: reflect compiledb lowering

build: damp-rev
	@$(TUP) .

# tup tracks nothing outside this tree, Damp's headers included. damp.rev names the Damp the
# experiments build against, its commit and a hash of any uncommitted change under inc/, and every
# rule that reads Damp takes it as an input, so a new Damp rebuilds them. Rewritten only on a change.
damp-rev:
	@{ git -C $(DAMP_INC)/.. rev-parse HEAD && git -C $(DAMP_INC)/.. diff HEAD -- inc | git hash-object --stdin; } > damp.rev.new 2> /dev/null || echo unknown > damp.rev.new
	@if cmp -s damp.rev.new damp.rev; then rm damp.rev.new; else mv damp.rev.new damp.rev && echo "[make] Damp changed: $$(head -c 12 damp.rev)"; fi

# cppfront is built from source/reflect.h, which is cppfront's own lowering of reflect.h2: a cycle
# tup can't hold. Lower it here, and rebuild only when the lowering changed.
reflect: build
	@cd ../source && ../damp/$(CPPFRONT) -q reflect.h2 -o ../damp/build/reflect.h.new
	@if cmp -s build/reflect.h.new ../source/reflect.h; then rm build/reflect.h.new; \
	else mv build/reflect.h.new ../source/reflect.h && echo "[make] source/reflect.h regenerated" && $(TUP) .; fi

lowering: reflect
	@sh tools/lowering-diff.sh $(CPPFRONT) .. "$(GXX)"

lowering-update: reflect
	@sh tools/lowering-diff.sh $(CPPFRONT) .. "$(GXX)" --update

compiledb:
	@$(TUP) compiledb
