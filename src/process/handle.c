#include "handle.h"
#include "SyscallProxy.h"

#include <fcntl.h>

struct ProcessHandle {
    ProcessPid pid;
    int32_t mem_fd;
};

ProcessHandle* process_handle_init(ProcessPid pid) {
    ProcessHandle* handle = malloc(sizeof(ProcessHandle));
    handle->pid = pid;
    handle->mem_fd = open("/dev/charproxy", O_RDWR);
    if(handle->mem_fd < 0) {
        perror("/dev/charproxy");
        free(handle);
        return NULL;
    }
    return handle;
}

bool process_handle_is_valid(ProcessHandle* handle) {
    return lseek(handle->mem_fd, 0, SEEK_CUR) >= 0 && process_pid_is_alive(handle->pid);
}

size_t process_handle_read(ProcessHandle* handle, MemoryAddress addr, void* buf, size_t size) {
    ssize_t ret = ProxyRead(handle->mem_fd, handle->pid, addr, buf, size);
    if(ret < 0) {
        perror("Error reading process memory");
        return 0;
    }
    return ret;
}

size_t process_handle_write(ProcessHandle* handle, MemoryAddress addr, void* buf, size_t size) {
    ssize_t ret = ProxyWrite(handle->mem_fd, handle->pid, addr, buf, size);
    if(ret < 0) {
        perror("Error writing process memory");
        return 0;
    }
    return ret;
}

void process_handle_free(ProcessHandle* handle) {
    close(handle->mem_fd);
    free(handle);
}
