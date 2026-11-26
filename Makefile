all:
ifeq ($(shell uname -s),Darwin)
	gcc -fPIC -shared -o lib1.dylib first.c
	gcc -fPIC -shared -o lib2.dylib second.c
	gcc main.c -o main
else
	gcc -fPIC -shared -o lib1.so first.c
	gcc -fPIC -shared -o lib2.so second.c
	gcc main.c -o main -ldl
endif

clean:
	rm -f *.o *.so *.dylib *.dll *.exe main
