```c
struct s_hash {
    /*
        we're using 21 bit hash numbers
        so we add a overhead of (2^21)/1024 = 2MB of overhead

        ulimit -s = 8192 = 8MB of stack limit
    */
    unsigned int hash:21;

}
```