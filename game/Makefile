CC			= cc
CFLAGS		= -O3 -Wall -Wextra #-Werror
LIBS		= -lSDL2 -L. -lm

HEADERS		= ./headers
SRC_DIR		= ./srcs
OBJ_DIR		= ./objs
EM_OBJ_DIR	= ./objs_wasm

CFLAGS		+= -I$(HEADERS)

EMSCRIPTEN	= emcc
EM_FLAGS	= $(CFLAGS) -s USE_SDL=2
EM_LDFLAGS	=	-lembind \
				-s WASM=1 \
				-s USE_SDL=2 \
				-s MODULARIZE=1 \
				-s ALLOW_MEMORY_GROWTH=1 \
				-s EXIT_RUNTIME=1 \
				-s EXPORT_NAME="createModule" \
				-s EXPORT_ES6=1 \
				-s ENVIRONMENT='web'

SRCS		=	cells.c		\
				game.c		\
				random.c	\
				utils.c		\
				sdl.c		\
				table.c

OBJS		= $(patsubst %.c, $(OBJ_DIR)/%.o, $(SRCS))
WASM_OBJS	= $(patsubst %.c, $(EM_OBJ_DIR)/%.o, $(SRCS))

NAME		= GameOfLife
EMNAME		= ./build/game.js

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(LIBS) $(OBJS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

wasm: $(EMNAME)

$(EMNAME): $(WASM_OBJS)
	@mkdir -p $(dir $@)
	$(EMSCRIPTEN) $(EM_FLAGS) $(EM_LDFLAGS) $(WASM_OBJS) -o $(EMNAME)

$(EM_OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(EMSCRIPTEN) $(EM_FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(NAME)

wfclean:
	rm -f ./build/game.js
	rm -f ./build/game.wasm
	rm -f ./build/game.data
	rm -rf ./$(EM_OBJ_DIR)

re: fclean wfclean all

.PHONY: all wasm clean fclean wfclean re
