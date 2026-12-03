METAL := xcrun --sdk macosx metal

.PHONY: all run lab clean

all: build/gemm.metallib

run: build/gemm build/gemm.metallib
	./build/gemm

lab: build/gemm_lab
	./build/gemm_lab

build/gemm_lab: src/gemm_lab.mm | build
	xcrun --sdk macosx clang++ -std=c++17 -O2 -fobjc-arc -Iinclude $< -framework Foundation -framework Metal -framework MetalPerformanceShaders -o $@

build/gemm: src/main.mm | build
	xcrun --sdk macosx clang++ -std=c++17 -fobjc-arc -Iinclude $< -framework Foundation -framework Metal -o $@

build/gemm.metallib: build/gemm.ir
	$(METAL) $< -o $@

build/gemm.ir: src/gemm.metal | build
	$(METAL) -c $< -o $@

build:
	mkdir -p $@

clean:
	rm -f build/gemm build/gemm.ir build/gemm.metallib build/gemm_lab
