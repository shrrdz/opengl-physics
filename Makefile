dir_build := build
dir_out := out
exe := ogl-physics

all: build run

clean:
	rm -rf $(dir_build)

setup:
	cmake -S . -B $(dir_build) -G Ninja

build:
	cmake --build $(dir_build)

run:
	$(MAKE) build
	$(dir_out)/$(exe)

.PHONY: build
