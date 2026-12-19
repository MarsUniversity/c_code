// echo "hello" | nc 127.0.0.1 7000
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <uv.h>

#define DEFAULT_ADDR    "127.0.0.1"
#define DEFAULT_PORT    7000
#define DEFAULT_BACKLOG 128

// Dev -------------------------------------------

#define BUFFER_NUM 10
#define BUFFER_SIZE 64

#define OBJPOOL 10

// typedef struct 

typedef struct buffer_t {
  char buffer[BUFFER_SIZE];
  struct buffer_t *next;
  // const size_t len = BUFFER_SIZE;
} buffer_t;

typedef struct {
  buffer_t pool[BUFFER_NUM];
  buffer_t *freelist;
  // uint16_t max_used;
} buffer_pool_t;
static buffer_pool_t gbuf;

void buffer_init(void) {
  for (int i=0; i<BUFFER_NUM - 1; ++i) {
    gbuf.pool[i].next = &(gbuf.pool[i + 1]);
  }
  gbuf.pool[BUFFER_NUM-1].next = nullptr;
  gbuf.freelist = gbuf.pool;

  // buf->max_used = 0;
}

char* buffer_malloc(void) {
  // if (gbuf->num_free == 0) return NULL;
  if (gbuf.freelist == nullptr) return nullptr;

  // for (int i=0; i<BUFFER_NUM; ++i) {
  //   if (buf->free[i] == true) {
  //     buf->free[i] = false;
  //     buf->num_free += -1;
  //     printf("buffer_malloc() num_free=%u\n", buf->num_free);
  //     return buf->ptrs[i];
  //   }
  // }

  buffer_t *next = gbuf.freelist;
  gbuf.freelist = gbuf.freelist->next; 

  return next->buffer;
}

int buffer_free(char *buf) {
  unsigned int i = ((uintptr_t)buf - (uintptr_t)gbuf.pool) / sizeof(buffer_t);

  assert(gbuf.pool[i].buffer == buf); // make sure addresses are same

  // add this object back into the freelist
  buffer_t *tmp = &(gbuf.pool[i]);
  tmp->next = gbuf.freelist;
  gbuf.freelist = tmp;
  // if (buf->num_free == BUFFER_NUM) return -1; // error: none used yet

  // for (int i=0; i<BUFFER_NUM; ++i) {
  //   if (buf->ptrs[i] == ptr) {
  //     buf->free[i] = true;
  //     buf->num_free += 1;
  //     memset(buf->ptrs[i], 0, BUFFER_SIZE);
  //     printf("buffer_free() num_free=%u\n", buf->num_free);
  //     ///////////////////////////
  //     // defrag free pointers?
  //     ///////////////////////////
  //     return 0; // success
  //   }
  // }

  // printf("FAIL: buffer_free() num_free=%u\n", buf->num_free);

  return -1; // couldn't find matching buffer
}

//------------------------------------------------

static uv_tcp_t sclient;

uv_loop_t *loop;
struct sockaddr_in addr;

typedef struct {
  uv_write_t req;
  uv_buf_t buf;
} write_req_t;

// static char buffer[10][64];
static uv_tcp_t clients[10];
static write_req_t sreq[10];

// void free_write_req(uv_write_t *req) {
//   write_req_t *wr = (write_req_t *)req;
//   free(wr->buf.base);
//   free(wr);
// }

void alloc_buffer(uv_handle_t *handle, size_t suggested_size, uv_buf_t *buf) {
  // buf->base = (char *)malloc(suggested_size);
  // buf->len  = suggested_size;
  // buf->base = buffer[0];
  // buf->len = 64;

  buf->base = buffer_malloc();
  buf->len = BUFFER_SIZE;
}

void on_close(uv_handle_t *handle) {
  // free(handle); // free client?
  // handle = nullptr;
  printf("on_close\n");
}

void echo_write(uv_write_t *req, int status) {
  if (status) {
    fprintf(stderr, "Write error %s\n", uv_strerror(status));
  }
  // free_write_req(req);

  write_req_t *wr = (write_req_t *)req;
  buffer_free(wr->buf.base);
}

void echo_read(uv_stream_t *client, ssize_t nread, const uv_buf_t *buf) {
  if (nread > 0) {
    // write_req_t *req = (write_req_t *)malloc(sizeof(write_req_t));
    // write_req_t sreq;
    write_req_t *req = &sreq[0];
    req->buf         = uv_buf_init(buf->base, nread);
    uv_write((uv_write_t *)req, client, &req->buf, 1, echo_write);
    printf("nread: %lu\n", nread);
    printf("buf->len: %lu\n", buf->len);
    if (buf->len > 0) printf("read[%lu]: %*s\n", nread, (int)nread, buf->base);
    return;
  }
  if (nread < 0) {
    if (nread != UV_EOF) fprintf(stderr, "Read error %s\n", uv_err_name(nread));
    uv_close((uv_handle_t *)client, on_close);
  }

  // free(buf->base); // free buffer
  buffer_free(buf->base);
}

void on_new_connection(uv_stream_t *server, int status) {
  if (status < 0) {
    fprintf(stderr, "New connection error %s\n", uv_strerror(status));
    // error!
    return;
  }

  printf("new connection\n");

#if 0
  uv_tcp_t *client = (uv_tcp_t *)malloc(sizeof(uv_tcp_t));
#else
  uv_tcp_t *client = &clients[0];
#endif


  uv_tcp_init(loop, client);
  if (uv_accept(server, (uv_stream_t *)client) == 0) {
    uv_read_start((uv_stream_t *)client, alloc_buffer, echo_read);
  } else {
    uv_close((uv_handle_t *)client, on_close);
  }
}

int main() {
  buffer_init();

  int err = 0;
  loop = uv_default_loop();

  uv_tcp_t server;
  uv_tcp_init(loop, &server);

  uv_ip4_addr(DEFAULT_ADDR, DEFAULT_PORT, &addr);

  uv_tcp_bind(&server, (const struct sockaddr *)&addr, 0);
  if  ((err = uv_listen((uv_stream_t *)&server, DEFAULT_BACKLOG, on_new_connection)) != 0) {
    fprintf(stderr, "Listen error %s\n", uv_strerror(err));
    return 1;
  }
  return uv_run(loop, UV_RUN_DEFAULT);
}