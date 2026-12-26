# Name

c_highlighting - testing c highlighting features

# Synopsis

```C
#define FOO 0
#define BAR 1

#define FOO() /* ... */
#define FOO(A, B, C) /* ... */
#define FOO(A, ...) /* ... */

struct foo {
    int x;
    int y;
    int z;
    int data[];
};

union bar {
    struct foo foo;
    int arr[3];
};

void foo();
void foo(void);
void foo(int x, int y, int z);
void foo(int x, ...);

extern int foo;
extern int bar[3];

extern int (*foo)(void);
extern int foo(int (*bar)(void));
extern int (*some_callback)(const char *param1, const char *param2,
                            const char *param3);
```
