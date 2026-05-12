#pragma once

#include "../memory/address.h"
#include <stddef.h>
#include <sys/types.h>

ssize_t ProxyRead(int fd, int pid, MemoryAddress addr, void *buf, size_t size);
ssize_t ProxyWrite(int fd, int pid, MemoryAddress addr, void *buf, size_t size);
