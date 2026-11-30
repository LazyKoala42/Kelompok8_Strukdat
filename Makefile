CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude -Ilibs -Ilibs/imgui $(shell pkg-config --cflags sdl2 2>/dev/null || echo "-I/usr/include/SDL2")
LDFLAGS = $(shell pkg-config --libs sdl2 2>/dev/null || echo "-lSDL2") -ldl

TARGET = bin/kamus_app
SRC_DIRS = src libs/imgui

SRCS = src/main.cpp \
       libs/imgui/imgui.cpp \
       libs/imgui/imgui_draw.cpp \
       libs/imgui/imgui_tables.cpp \
       libs/imgui/imgui_widgets.cpp \
       libs/imgui/imgui_impl_sdl2.cpp \
       libs/imgui/imgui_impl_sdlrenderer2.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "=========================================================="
	@echo "Build Sukses! Jalankan aplikasi dengan: ./bin/kamus_app"
	@echo "atau ketik: make run"
	@echo "=========================================================="

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

	# Salin folder data ke direktori build otomatis
add_custom_command(TARGET kamus_app POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/data
        $<TARGET_FILE_DIR:kamus_app>/data
)

# Salin folder assets hanya jika tersedia
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    add_custom_command(TARGET kamus_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:kamus_app>/assets
    )
endif()

# Target CLI, Unit Test, dan Benchmark (tanpa dependensi SDL2)
add_executable(test_hashmap tests/test_hashmap.cpp)
add_executable(benchmark_hashmap tests/benchmark_hashmap.cpp)
add_executable(cli_kamus tools/cli_kamus.cpp)

run: $(TARGET)
	@./$(TARGET)

clean:
	rm -rf bin $(OBJS)

.PHONY: all run clean
