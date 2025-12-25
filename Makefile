run: temp/main
	./temp/main

temp/main: main.c
	mkdir -p temp
	gcc main.c -o temp/main

clean:
	rm -rf temp