# Cache22 Server

This is a simple in memory DB server implemented in `C` language. Multiple clients can connect through `telnet`. Underlying DB uses a `tree` structure for storing key-value, along with a `hash table` on top which acts as a caching layer, which stores the pointer location of the recently searched leaf.

[[_TOC_]]

## TODO

- [ ] implement client 
- [ ] implement all the commands
- [ ] linking hashtable with the tree for better search time complexity
- [ ] handling multiple clients using `epoll()`
- [ ] adding cache eviction policy for hashtable.
- [ ] benchmarking test results
    - memory usage
    - search time complexity with different kinds of datasets
- [ ] optimizing the tree structure with data structures like `prefix tree` or `radix tree`.
