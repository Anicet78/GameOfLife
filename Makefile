CC			= cc
CC_WIN		= x86_64-w64-mingw32-gcc

CFLAGS		= -Wall -Wextra -Werror -lSDL2 -ggdb
LIBS		= -lSDL2 -L. -lm

INCLUDES	= includes/
SRC_DIR		= srcs/
OBJ_DIR		= objs/

CFLAGS		+= -I$(INCLUDES)

SDL2_PATH	= /home/agruet/SDL2-2.30.8/x86_64-w64-mingw32
CFLAGS_WIN	= -Wall -Wextra -Werror -L. -I$(SDL2_PATH)/include -L$(SDL2_PATH)/lib -lmingw32 -lSDL2main -lSDL2 -mwindows -m64 -lm -static -lwinmm -lole32 -luuid -lcomdlg32 -lversion -limm32 -lsetupapi -lcfgmgr32 -loleaut32

SRC			= cells.c game.c random.c utils.c sdl.c table.c
SRC_WIN		= $(SRC) win.c
OBJ			= $(patsubst %.c, $(OBJ_DIR)%.o, $(SRC))
OBJ_WIN		= $(patsubst %.c, $(OBJ_DIR)_win/%.o, $(SRC_WIN))

NAME		= GameOfLife
NAME_WIN	= GameOfLife.exe

RC			= x86_64-w64-mingw32-windres
RES_FILE	= win/resource.rc
RES_OBJ		= $(OBJ_DIR)/_win/resource.o

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LIBS)

exe: $(NAME_WIN)

$(NAME_WIN): $(OBJ_WIN) $(RES_OBJ)
	$(CC_WIN) -o $(NAME_WIN) $(OBJ_WIN) $(RES_OBJ) $(CFLAGS_WIN)

$(RES_OBJ): $(RES_FILE)
	$(RC) $(RES_FILE) -o $(RES_OBJ)

$(OBJ_DIR)_win/%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	$(CC_WIN) $(CFLAGS_WIN) -c $< -o $@

$(OBJ_DIR)%.o: $(SRC_DIR)%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(NAME_WIN)

re: fclean all

.PHONY: all exe clean fclean re
