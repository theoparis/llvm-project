//===-- Implementation header for __sF ------------------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIBC_SRC_ANDROID___SF_H
#define LLVM_LIBC_SRC_ANDROID___SF_H

#include "src/__support/File/linux/file.h"
#include "src/__support/macros/config.h"

namespace LIBC_NAMESPACE_DECL {

// A bionic FILE is 152 bytes on 64-bit Linux. Keep the LinuxFile at offset
// zero and pad only the __sF elements, leaving ordinary stream layouts alone.
struct StandardStream {
  LinuxFile file;
  uint8_t padding[152 - sizeof(LinuxFile)];

  constexpr StandardStream(int file_descriptor, uint8_t *buffer,
                           size_t buffer_size, int buffer_mode, bool owned,
                           FileMode mode, bool owned_file = true,
                           bool settle_buffer_mode = false)
      : file(file_descriptor, buffer, buffer_size, buffer_mode, owned, mode,
             owned_file, settle_buffer_mode),
        padding{} {}
};

// stdin, stdout and stderr, in that order.
using StandardStreams = StandardStream[3];
extern StandardStreams __sF;

} // namespace LIBC_NAMESPACE_DECL

#endif // LLVM_LIBC_SRC_ANDROID___SF_H
