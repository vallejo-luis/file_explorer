
# Minimalist POSIX Compliant Directory Lister

A ls clone written in C (Work in Progress).

# Features
- Visual representations of the file permissions (rwxr-xr-x).
- Display size of the file in bytes.
- Detection of file types (file, directory, sockets, links, etc).


# Output example:
    drwxr-xr-x    106    .
    drwxr-xr-x    106    ..
    drwxr-xr-x    0    Directory1
    -rw-r--r--    0    temp.py
    -rw-r--r--    0    test.java
    lrwxrwxrwx    7    symlink_test
    -rw-r--r--    97    eje.c
    -rwxr-xr-x    12520    a.out


# Design Decisions
- Use of the family of syscalls *at focusing in the use of file descriptors instead of string, avoiding the complexity, and security concerns of the last one while improving the optimization.
- Use of bit-masking for getting the file permissions and type, ensuring a better optimization.


# Compilation
- Clone the repo.
- cd into the directory
- execute 'make'


# Run instructions
- ./fil_exp <<irectory path>>


# TODO
- Replace fstatat with statx (this will drop off the POSIX compliance on trade off for a better optimization).
- Implement readlinkat() for getting the name of the files that the links point at.
- Implement a recursive function to go down a directory tree.
- Display file size values on a human readable format.
