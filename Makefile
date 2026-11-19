NAME:=pickpkt

SRC_DIR:=src
INCLUDE_DIR:=include
LIB_DIR:=lib
BUILD_DIR:=bin

CORE_FILES := $(wildcard ${SRC_DIR}/core/*.cpp)
NETWORK_FILES:=$(wildcard ${SRC_DIR}/network/*.cpp)
SRC_FILES:=$(wildcard ${SRC_DIR}/*.cpp) ${CORE_FILES} ${NETWORK_FILES}

BINARY:=${BUILD_DIR}/${NAME}
RELEASE_BIN:=${BUILD_DIR}/release/${NAME}

DEBUG_FLAGS:=-Wall -Wextra -g -fsanitize=address
LIB_FLAGS:= -limgui -lGL -ldl -lpthread # For imgui

build ${BINARY}: ${SRC_FILES}
	mkdir -p ${BUILD_DIR}
	g++ ${SRC_FILES} ${DEBUG_FLAGS} -I${INCLUDE_DIR} -L${LIB_DIR} ${LIB_FLAGS} -o ${BINARY}

run: ${BINARY}
	${BINARY}
