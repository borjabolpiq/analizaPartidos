CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

TARGET = rutas_futbol
GEN_TARGET = generar_datos

SRC_MAIN = src/main.cpp
SRC_GEN = src/generar_datos.cpp

all: $(TARGET) $(GEN_TARGET)

$(TARGET): $(SRC_MAIN)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC_MAIN)

$(GEN_TARGET): $(SRC_GEN)
	$(CXX) $(CXXFLAGS) -o $(GEN_TARGET) $(SRC_GEN)

datos: $(GEN_TARGET)
	./$(GEN_TARGET)

clean:
	rm -f $(TARGET) $(GEN_TARGET)
