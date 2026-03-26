default:

clean:
	rm hashmap

build:
	gcc hashmap.c -o hashmap

test:
	gcc hashmap.c -Wall -o hashmap
