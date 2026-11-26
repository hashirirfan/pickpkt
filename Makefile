NAME:=pickpkt
CC:=g++
SRC_DIR:=src
INCLUDE_DIR:=include
LIB_DIR:=lib
BUILD_DIR:=bin

# UI code is not added until it is integerated
SRC_DIRS:= src src/core src/network src/io

SRC:= $(foreach D, $(SRC_DIRS), $(wildcard ${D}/*.cpp))
OBJ:= $(SRC:%=${BUILD_DIR}/%.o)
DEPS:= $(OBJ:%.o=%.d)

BINARY:=${BUILD_DIR}/${NAME}
RELEASE_BIN:=${BUILD_DIR}/release/${NAME}

DEP_FLAGS:= -MMD -MP
CFLAGS:=-Wall -Wextra 
DEBUG_FLAGS:= -g -fsanitize=address
LIB_FLAGS:= -lraven -lX11 -ldl -lpthread -lm


${BINARY}: ${OBJ}
	${CC} ${OBJ} -o $@ -L${LIB_DIR} ${LIB_FLAGS} ${DEBUG_FLAGS}

${BUILD_DIR}/%.cpp.o: %.cpp 
	mkdir -p $(dir $@)
	${CC} ${CFLAGS} ${DEP_FLAGS} -I${INCLUDE_DIR} -c $< -o $@

run: ${BINARY}
	${BINARY}

clean:
	rm -Rf ${BUILD_DIR}/*

-include ${DEPS}

.PHONY: ${BINARY}
