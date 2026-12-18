# Build:  make        Run:  ./spartan_maps   then open http://localhost:8080
# Compiles every .cpp file in this folder, so keep only one main() here (server.cpp's).
# Windows (MinGW): add -lws2_32 to LIBS.
CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
LIBS = -pthread

spartan_maps: $(wildcard *.cpp) $(wildcard *.h)
	$(CXX) $(CXXFLAGS) $(wildcard *.cpp) -o spartan_maps $(LIBS)

clean:
	rm -f spartan_maps
