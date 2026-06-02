.PHONY: build

cmake:
	cmake -B ./build 

build: cmake
	cmake --build ./build

run: build
	./build/entity-component-system
