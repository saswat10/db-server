## Cache22

- in-memory database - it is not saved to disk, it is basically like a RAM memory
- *why?* faster reads and writes, but why is the need for this
- if there's no DB updates, we fetch directly instead of calling the DB again and again. Useful for multiple READ operations.

another reason:
```
SESSION ID = sadferqekjlhadwaj
web broswer <---> server
temporary info
```

Most used In memory database = REDIS
