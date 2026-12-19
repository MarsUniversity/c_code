#include <stdio.h>  // printf
#include <string.h> // memset
#include <assert.h>

#define NUM_OBJECTS 10000
#define NUM_ROUNDS 100

typedef struct {
  int x,y,z;
} vec_t;

typedef struct pool_obj_t {
  vec_t vec;
  struct pool_obj_t *next;
} pool_obj_t;

static pool_obj_t pool_objs[NUM_OBJECTS] = {{0}};
static pool_obj_t *freelist = nullptr;

vec_t* vec_malloc(void);
void vec_free(vec_t *vec);
void vec_init(void);

// will run before main() starts
__attribute__((constructor)) void vec_init(void) {
// void vec_init(size_t obj_size) {
  assert(NUM_OBJECTS > 0);
  for (int i=0; i<NUM_OBJECTS-1; ++i) {
    pool_objs[i].next = &(pool_objs[i+1]);
  }
  pool_objs[NUM_OBJECTS-1].next = nullptr;
  freelist = pool_objs;
}

vec_t* vec_malloc(void) {
  if (freelist) {
    pool_obj_t * result = freelist;
    freelist = freelist->next;
    return &(result->vec);
  }
  return nullptr;
}

void vec_free(vec_t *vec) {
  // figure out where in the pool this is
  unsigned int i = ((uintptr_t)vec - (uintptr_t)pool_objs) / sizeof(pool_obj_t);

  assert(&(pool_objs[i].vec) == vec); // make sure addresses are same

  // add this object back into the freelist
  pool_obj_t *tmp = &(pool_objs[i]);
  tmp->next = freelist;
  freelist = tmp;
}

int main(void) {
  // vec_init();

  for (int j=0; j<NUM_ROUNDS; ++j) {
    vec_t *vecs[NUM_OBJECTS] = {0};
    for (int i=0; i<NUM_OBJECTS; ++i) {
      vecs[i] = vec_malloc();
    }

    printf("> round: %d\n", j);

    for (int i=0; i<NUM_OBJECTS; ++i) {
      vec_free(vecs[i]);
    }
}
  return 0;
}