mkdir build -ErrorAction SilentlyContinue
cmake -GNinja -DCMAKE_BUILD_TYPE=DEBUG -S . -B build
