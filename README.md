# POC HTTP File Server

A minimal single-request HTTP file server in C. Accepts one GET request, serves the file, then exits.

## Build

```bash
gcc server.c
```

## Usage

1. Run the server using strace to see details
```bash
strace ./a.out
```
2. Request the file
```bash
curl http://localhost:8080/index.html
```
