CC = gcc
CFLAGS = -g -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
TARGET = main
SRC = main.c \
      intro/intro.c \
      menu.c \
      typing_test.c \
      modules/shared_module_utils.c \
      modules/module_router.c \
      modules/module_select.c \
      modules/module0/about_vim.c\
      modules/module1/level_select.c \
      modules/module1/level1.c \
      modules/module1/level2.c \
      modules/module1/level3.c \
      modules/module1/level4.c \
      modules/module2/level_select.c \
      modules/module2/level1.c \
      modules/module2/level2.c \
      modules/module2/level3.c \
      modules/module2/level4.c \
      modules/module3/level_select.c \
      modules/module3/module3_levels.c \
      modules/module3/level1.c \
      modules/module3/level2.c \
      modules/module3/level3.c \
      modules/module3/level4.c

$(TARGET): $(SRC)
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
