# Extra flags passed to CMake when configuring, e.g. -G Ninja -DCMAKE_CXX_COMPILER=g++
CMAKE_FLAGS ?=
# portable without minGW sfml
# all: configure the build/ folder and compile the hospital executable
all:
	cmake -S . -B build $(CMAKE_FLAGS)
	cmake --build build --config Release

# run: build if needed, then start the simulation
run: all
	./build/hospital

# clean: delete the build/ folder
clean:
	cmake -E rm -rf build