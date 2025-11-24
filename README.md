# Compilation des tests de .so 

g++ -shared -o libplugin1.so plugin1.cpp -fPIC
g++ -shared -o libplugin2.so plugin2.cpp -fPIC
g++ -g -o main main.cpp -ldl

