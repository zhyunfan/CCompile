OBJECTS=
INCLUDES= -I./

all:${OBJECTS}
	gcc main.C ${OBJECTS} ${INCLUDES} -g -o ./main

clean:
	rm ./main
	rm -rf ${OBJECTS}