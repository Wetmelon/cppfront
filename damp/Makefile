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

.PHONY: all build reflect lowering lowering-update compiledb

TUP := tup --quiet --no-environ-check
CPPFRONT := build/cppfront.exe

# The tup root is the repo root, so tup tracks cppfront's own sources.
ifeq ($(wildcard ../.tup),)
$(info [make] no tup database; running tup init at the repo root)
$(shell cd .. && tup init > /dev/null)
endif

-include ../tup.config
GXX := $(if $(CONFIG_COMPILER_PATH),$(CONFIG_COMPILER_PATH)/g++,g++)

all: reflect compiledb lowering

build:
	@$(TUP) .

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
