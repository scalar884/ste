#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: ste your.file\n");
    return 0;
  }

  /* enter terminal alternate buffer */
  printf("\033[?1049h");

  struct termios oldt, newt;
  char ch;
  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);

  size_t buffer_size = 1024;
  size_t ind = 0;
  char *context = malloc(buffer_size);
  context[0] = '\0';
  int lines = 1;

  /* load file content if exists */
  FILE *file_in = fopen(argv[1], "r");
  if (file_in) {
    fseek(file_in, 0, SEEK_END);
    long fsize = ftell(file_in);
    fseek(file_in, 0, SEEK_SET);

    if (fsize > 0) {
      buffer_size = fsize + 1024;
      context = realloc(context, buffer_size);
      fread(context, 1, fsize, file_in);
      context[fsize] = '\0';
      ind = fsize;

      lines = 1;
      for (size_t i = 0; i < ind; i++) {
        if (context[i] == '\n')
          lines++;
      }
    }
    fclose(file_in);
  }

  /* update screen with status bar */
  void update_screen() {
    printf("\033[2J\033[H\033[999B \033[47;30m Ste  ┃  Lines: %d  ┃  File: "
           "%s \033[0m \033[H",
           lines, argv[1]);
    printf("%s", context);
    fflush(stdout);
  }

  update_screen();

  while (1) {
    ch = getchar();

    /* exit on ctrl+x */
    if (ch == 24) {
      break;
    }

    if (ind + 2 >= buffer_size) {
      buffer_size *= 2;
      char *temp = realloc(context, buffer_size);
      context = temp;
    }

    if (ch == 127) {
      if (ind > 0) {
        ind--;
        if (context[ind] == '\n') {
          lines--;
        }
        context[ind] = '\0';
        printf("\b \b");
        update_screen();
        continue;
      }
    }

    if (ch == '\n') {
      context[ind++] = '\n';
      context[ind] = '\0';
      printf("\n");
      lines++;
      update_screen();
      continue;
    }

    context[ind++] = ch;
    context[ind] = '\0';
    update_screen();
  }

  /* save file and cleanup */
  FILE *file_out = fopen(argv[1], "w");
  if (file_out) {
    fputs(context, file_out);
    fclose(file_out);
  }

  free(context);
  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  printf("\033[?1049l");

  return 0;
}
