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

```sh
cut -d" " -f1 out.txt | head
```

naive hash function generates around 97.55 % of duplicates.

- [ ] Next step would be to implement better hash function 
- [ ] Use it with our tree to store the pointer addresses of the leaf for faster lookups.