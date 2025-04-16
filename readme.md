# https://cmake.org/cmake/help/latest/guide/tutorial/Adding%20a%20Library.html
Generate build system :
(generates cmake files inside build) 
# cd build
# cmake .. -DUSE_MY_SQRT=OFF

Now actually build/compile
# cmake --build . --verbose
# ./bin/debug/first.exe
# cmake --build . --target clean