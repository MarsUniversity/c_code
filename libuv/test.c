#include <stdio.h>
#include <stdlib.h>
#include <uv.h>

static uv_loop_t sloop;

int main(void) {
  printf("Start!\n");
  // uv_loop_t *loop = malloc(sizeof(uv_loop_t));
  uv_loop_t *loop = &sloop;
  uv_loop_init(loop);

  printf("Now quitting.\n");
  uv_run(loop, UV_RUN_DEFAULT);

  uv_loop_close(loop);
  // free(loop);
  return 0;
}