CMAKE_FLAGS ?=

all:
	cmake -S . -B build $(CMAKE_FLAGS)
	cmake --build build --config Release

# run: build if needed, then start the simulation
run: all
	./build/hospital

# clean: delete the build/ folder
clean:
	cmake -E rm -rf build
