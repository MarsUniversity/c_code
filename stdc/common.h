#pragma once

/*
Do the check in order sice it is >=

#if __C23__
...
#elif __C17__
...
#elif __C11__
...
#else
...
#endif
*/
#ifndef __C23__
#define __C23__ (__STDC_VERSION__ >= 202311L)
#endif
#ifndef __C17__
#define __C17__ (__STDC_VERSION__ >= 201710L)
#endif
#ifndef __C11__
#define __C11__ (__STDC_VERSION__ >= 201112L)
#endif