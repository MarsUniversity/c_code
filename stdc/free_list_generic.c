#include <stdio.h>  // printf
#include <string.h> // memset
#include <stdlib.h> // rand
#include <stdint.h>
#include <assert.h>


typedef struct {
  int x,y,z;
} vec_t;

typedef struct {
  char *string;
  int len;
} view_t;

typedef union {
  vec_t vec;
  view_t view;
} stuff_t;

constexpr size_t NUM_OBJECTS = 10000;
constexpr size_t NUM_ROUNDS = 100;
constexpr size_t OBJECT_SIZE = sizeof(stuff_t);

typedef struct pool_obj_t {
  uint8_t obj[OBJECT_SIZE];
  struct pool_obj_t *next;
} pool_obj_t;

static pool_obj_t pool_objs[NUM_OBJECTS] = {{0}};
static pool_obj_t *freelist = nullptr;
static size_t pool_used = 0;

void* obj_malloc(void);
void obj_free(void *obj);
void obj_init(void);

// will run before main() starts
__attribute__((constructor)) void obj_init(void) {
  assert(NUM_OBJECTS > 0);
  for (int i=0; i<NUM_OBJECTS-1; ++i) {
    pool_objs[i].next = &(pool_objs[i+1]);
  }
  pool_objs[NUM_OBJECTS-1].next = nullptr;
  freelist = pool_objs;
}

__attribute__((destructor)) void obj_cleanup(void) {
  printf("bye ...\n");
}

void* obj_malloc(void) {
  if (freelist != nullptr) {
    pool_obj_t *result = freelist;
    freelist = freelist->next;
    pool_used++;
    return &(result->obj);
  }
  return nullptr;
}

void obj_free(void *obj) {
  // figure out where in the pool this is
  unsigned int i = ((uintptr_t)obj - (uintptr_t)pool_objs) / sizeof(pool_obj_t);

  assert(&(pool_objs[i].obj) == obj); // make sure addresses are same

  // add this object back into the freelist
  pool_obj_t *tmp = &(pool_objs[i]);
  tmp->next = freelist;
  freelist = tmp;
  pool_used--;
}

// int main(void) {
//   for (int j=0; j<NUM_ROUNDS; ++j) {
//     const int numobjs = rand() % NUM_OBJECTS;
//     // const int numobjs = NUM_OBJECTS;
//     vec_t *vecs[numobjs];

//     // get all
//     for (int i=0; i<numobjs; ++i) {
//       vecs[i] = (vec_t*)obj_malloc();
//     }

//     // free 1/2
//     for (int i=0; i<numobjs/2; ++i) {
//       obj_free((void*)vecs[i]);
//     }

//     // get 1/2
//     for (int i=0; i<numobjs/2; ++i) {
//       vecs[i] = (vec_t*)obj_malloc();
//     }

//     // free all
//     for (int i=0; i<numobjs; ++i) {
//       obj_free((void*)vecs[i]);
//     }

//     printf("> round: %d, allocated %d objects\n", j, numobjs);
//   }

//   return 0;
// }

int main(void) {
  stuff_t *s = obj_malloc();
  view_t *v = &s->view;
  v->string = "hello";
  v->len = 5;
  printf("> %*s\n", v->len, v->string);
  printf("> sizeof(vec_t): %lu\n", sizeof(vec_t));
  printf("> sizeof(view_t): %lu\n", sizeof(view_t));
  printf("> sizeof(stuff_t): %lu\n", sizeof(stuff_t));
  obj_free(s);
  return 0;
} 
