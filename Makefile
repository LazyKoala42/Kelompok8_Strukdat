CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude -Ilibs -Ilibs/imgui $(shell pkg-config --cflags sdl2 2>/dev/null || echo "-I/usr/include/SDL2")
LDFLAGS = $(shell pkg-config --libs sdl2 2>/dev/null || echo "-lSDL2") -ldl

TARGET = bin/kamus_app
TEST_TARGET = bin/test_hashmap
BENCH_TARGET = bin/benchmark_hashmap
CLI_TARGET = bin/cli_kamus

SRCS = src/main.cpp \
       libs/imgui/imgui.cpp \
       libs/imgui/imgui_draw.cpp \
       libs/imgui/imgui_tables.cpp \
       libs/imgui/imgui_widgets.cpp \
       libs/imgui/imgui_impl_sdl2.cpp \
       libs/imgui/imgui_impl_sdlrenderer2.cpp

OBJS = $(SRCS:.cpp=.o)
HEADERS = $(wildcard include/*.hpp)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "=========================================================="
	@echo "Build Sukses! Jalankan aplikasi dengan: ./bin/kamus_app"
	@echo "atau ketik: make run"
	@echo "=========================================================="

src/main.o: src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	@./$(TARGET)

# Unit test CustomHashMap + konsistensi file kamus (tanpa jendela GUI)
test: $(TEST_TARGET)
	@./$(TEST_TARGET)

$(TEST_TARGET): tests/test_hashmap.cpp include/HashMap.hpp include/Dictionary.hpp include/EasterEgg.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@

# Benchmark performa hash map (Christian Ricardo)
benchmark: $(BENCH_TARGET)
	@./$(BENCH_TARGET)

$(BENCH_TARGET): tests/benchmark_hashmap.cpp include/Benchmark.hpp include/HashMap.hpp include/EasterEgg.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@

# Kamus versi terminal / CLI (Christian Ricardo)
cli: $(CLI_TARGET)
	@./$(CLI_TARGET)

$(CLI_TARGET): tools/cli_kamus.cpp include/HashMap.hpp include/Dictionary.hpp include/EasterEgg.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf bin $(OBJS)

.PHONY: all run test benchmark cli clean
