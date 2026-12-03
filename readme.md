# C Examples

A place to store some snippets of C code.

## Standard C Stuff
- `colors.c`: bash terminal colors
- `daemon.c`: process that runs in the background
- `linked_list.c`
- `signals.c`: signals like interrupt from crtl-c
- `time.c`: nicer time functions like `sleep_ms()`
- `udp.c`: networking using UDP
- `x-macro.c`: C preprocessor macro fun! :P

## `libuv` Stuff
- `tcp-echo-server.c`

## Misc Stuff

Remove `.DS_Store` from git:

```
find . -name .DS_Store -print0 | xargs -0 git rm -f --ignore-unmatch   
```

# MIT License

**Copyright (c) 2026 Mars University**

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
