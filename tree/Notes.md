```sh
$ man 3 time
```

in order to look at the low level implementation of `time` command, we can use strace-- will give us the system call used to find the time

```sh
saswat@DESKTOP-B447EIG:~/db-server$ strace -f  bash -c "time ls" 2>&1 | grep -i time
execve("/usr/sbin/bash", ["bash", "-c", "time ls"], 0x7fffd984ac18 /* 41 vars */) = 0
openat(AT_FDCWD, "/usr/lib/locale/en_US.UTF-8/LC_TIME", O_RDONLY|O_CLOEXEC) = -1 ENOENT (No such file or directory)
openat(AT_FDCWD, "/usr/lib/locale/en_US.utf8/LC_TIME", O_RDONLY|O_CLOEXEC) = 3
getrusage(RUSAGE_SELF, {ru_utime={tv_sec=0, tv_usec=0}, ru_stime={tv_sec=0, tv_usec=9166}, ...}) = 0
getrusage(RUSAGE_CHILDREN, {ru_utime={tv_sec=0, tv_usec=0}, ru_stime={tv_sec=0, tv_usec=0}, ...}) = 0
[pid  7298] statfs("/sys/fs/selinux", {f_type=SYSFS_MAGIC, f_bsize=4096, f_blocks=0, f_bfree=0, f_bavail=0, f_files=0, f_ffree=0, f_fsid={val=[0xebed780d, 0x5821236c]}, f_namelen=255, f_frsize=4096, f_flags=ST_VALID|ST_NOSUID|ST_NODEV|ST_NOEXEC|ST_NOATIME}) = 0
[pid  7298] openat(AT_FDCWD, "/usr/lib/locale/en_US.UTF-8/LC_TIME", O_RDONLY|O_CLOEXEC) = -1 ENOENT (No such file or directory)
[pid  7298] openat(AT_FDCWD, "/usr/lib/locale/en_US.utf8/LC_TIME", O_RDONLY|O_CLOEXEC) = 3
--- SIGCHLD {si_signo=SIGCHLD, si_code=CLD_EXITED, si_pid=7298, si_uid=1000, si_status=0, si_utime=0, si_stime=0} ---
getrusage(RUSAGE_SELF, {ru_utime={tv_sec=0, tv_usec=0}, ru_stime={tv_sec=0, tv_usec=10101}, ...}) = 0
getrusage(RUSAGE_CHILDREN, {ru_utime={tv_sec=0, tv_usec=5076}, ru_stime={tv_sec=0, tv_usec=0}, ...}) = 0
```


```sh
saswat@DESKTOP-B447EIG:~/db-server/tree$ for x in $(sort -R wl.txt | head -1000); do echo "${x}asdfj"; done > wl.searches.txt
```
```sh
saswat@DESKTOP-B447EIG:~/db-server/tree$ sort -R wl.txt | tail -49000 >> wl.searches.txt 
```