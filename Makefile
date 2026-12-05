NAME:=pickpkt
CC:=g++
SRC_DIR:=src
INCLUDE_DIR:=include
LIB_DIR:=lib
BUILD_DIR:=bin

SRC_DIRS:= src src/core src/network src/io src/ui

SRC:= $(foreach D, $(SRC_DIRS), $(wildcard ${D}/*.cpp))
OBJ:= $(SRC:%=${BUILD_DIR}/%.o)
DEPS:= $(OBJ:%.o=%.d)

BINARY:=${BUILD_DIR}/${NAME}
RELEASE_BIN:=${BUILD_DIR}/release/${NAME}

DEP_FLAGS:= -MMD -MP
CFLAGS:=-Wall -Wextra 
DEBUG_FLAGS:= -g -fsanitize=address
RELEASE_FLAGS:= -O3
LIB_FLAGS:= -lraven -lX11 -ldl -lpthread -lm
CPP_STD= -std=c++20


${BINARY}: ${OBJ}
	${CC} ${OBJ} -o $@ -L${LIB_DIR} ${LIB_FLAGS} ${DEBUG_FLAGS}

${BUILD_DIR}/%.cpp.o: %.cpp 
	mkdir -p $(dir $@)
	${CC} ${CFLAGS} ${CPP_STD} ${DEP_FLAGS} -I${INCLUDE_DIR} -c $< -o $@

release: 
	mkdir -p ${dir ${RELEASE_BIN}}
	${CC} ${CPP_STD} -I${INCLUDE_DIR} -L${LIB_DIR} ${SRC} -o ${RELEASE_BIN} ${LIB_FLAGS} ${RELEASE_FLAGS}

run: ${BINARY}
	${BINARY}

clean:
	rm -Rf ${BUILD_DIR}/*

-include ${DEPS}

.PHONY: ${BINARY}
