INCLUDES = include
FILES = src/mem.c
FLAGS = -Wall -Wextra -pedantic -fPIC $(DEBUG_FLAGS) $(OPTIMIZATION_FLAGS)
DEBUG_FLAGS = -g -DGCL_DEBUG -fanalyzer -Wshadow -Wconversion -Wdouble-promotion -Wundef -fsanitize=address,undefined
OPTIMIZATION_FLAGS = 
OBJECTS = mem linked_list tree_set tree_map string obj/debug.o
OBJECTFILES = obj/mem.o obj/linked_list.o obj/tree_set.o obj/tree_map.o obj/string.o obj/debug.o


release export_all_libs shared_lib static_lib: DEBUG_FLAGS = 
release export_all_libs shared_lib static_lib: OPTIMIZATION_FLAGS = -O3

export_all_libs: shared_lib static_lib
	@echo "\nCompilation finished! Copying headers and library files to /usr/include and /usr/lib"
	sudo cp include/* /usr/include
	sudo cp lib/libgcl.so /usr/lib/libgcl.so
	sudo cp lib/libgcl.a  /usr/lib/libgcl.a
	@echo "\nInstallation finished!\n"

shared_lib: release
	@echo "Compiling shared object file"
	gcc -shared $(OBJECTFILES) -o lib/libgcl.so $(FLAGS)

static_lib: debug
	@echo "Compiling static lib"
	ar rcs lib/libgcl.a $(OBJECTFILES)

docs: release
	doxygen doxyfile
	xdg-open docs/html/index.html

release: $(OBJECTS)
	@echo "Compiled all object-files successfully\n"

debug: $(OBJECTS)
	@echo "Compiled all object-files successfully\n"

linked_list:
	gcc -c src/linked_list.c -I $(INCLUDES) -o obj/linked_list.o $(FLAGS)

tree_set:
	gcc -c src/tree_set.c -I $(INCLUDES) -o obj/tree_set.o $(FLAGS)

tree_map:
	gcc -c src/tree_map.c -I $(INCLUDES) -o obj/tree_map.o $(FLAGS)

mem:
	gcc -c src/mem.c -I $(INCLUDES) -o obj/mem.o $(FLAGS)

test_mem: mem
	gcc test/test_mem.c obj/mem.o -I $(INCLUDES) -o test/a.out $(FLAGS)
	test/a.out

string:
	gcc -c src/string.c -I $(INCLUDES) -o obj/string.o $(FLAGS)

obj/debug.o:
	gcc -c src/debug.c -I $(INCLUDES) -o obj/debug.o $(FLAGS)
