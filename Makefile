# Build and test the portable core with MinGW g++ (or any g++/clang++).
#   make            build all test exes
#   make test       run all tests
#   make test-ecs   run one area (ecs, data, prc, sg)
# Areas are discovered by directory: src/core/<area>/*.cpp + tests/<area>/*.cpp -> build/test_<area>.exe
# Every area links src/core/common. Cross-area deps: list them in AREA_DEPS below.
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O1 -g -Wall -Wextra -Isrc/core -Itests/common
AREAS    := ecs data prc sg app integ dlgpreset dlgdata review
# prc and sg may use ecs/data headers through interfaces only; add real deps here if needed.
AREA_DEPS_prc :=
AREA_DEPS_ecs :=
AREA_DEPS_data :=
AREA_DEPS_sg :=
# Wave 2 areas link the finished layers (not each other, while they are in progress).
AREA_DEPS_app := ecs data sg
AREA_DEPS_integ := ecs data sg prc
AREA_DEPS_dlgpreset := ecs data sg
AREA_DEPS_dlgdata := ecs data sg
# Review tests (docs/review_safety.md): characterisation tests of the ecs layer; no src/core/review.
AREA_DEPS_review := ecs

COMMON_SRC := $(wildcard src/core/common/*.cpp) tests/common/minitest_main.cpp
srcs = $(wildcard src/core/$(1)/*.cpp) $(foreach d,$(AREA_DEPS_$(1)),$(wildcard src/core/$(d)/*.cpp)) $(wildcard tests/$(1)/*.cpp)

all: $(foreach a,$(AREAS),build/test_$(a).exe)

build/test_%.exe: FORCE
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ $(COMMON_SRC) $(call srcs,$*)

test: all
	@fail=0; for a in $(AREAS); do echo "== $$a"; ./build/test_$$a.exe || fail=1; done; exit $$fail

test-%: build/test_%.exe
	./build/test_$*.exe

FORCE:
.PHONY: all test FORCE
