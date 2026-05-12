#include "SyscallProxy.h"

#include <sys/ioctl.h>
#include "../../ProxyDriver/ioctl_proxy.h"

ssize_t ProxyRead(int fd, int pid, MemoryAddress addr, void *buf, size_t size) {
    struct proxy_request req = {
        .pid = pid,
        .addr = addr,
        .size = size,
        .buf = buf,
    };
    return ioctl(fd, IOCTL_READ, &req);
}

ssize_t ProxyWrite(int fd, int pid, MemoryAddress addr, void *buf, size_t size) {
    struct proxy_request req = {
        .pid = pid,
        .addr = addr,
        .size = size,
        .buf = buf,
    };
    return ioctl(fd, IOCTL_WRITE, &req);
}
